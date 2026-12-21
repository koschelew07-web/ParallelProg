import numpy as np
import subprocess
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
from pathlib import Path

ROOT = Path(r"D:\ParallelProg-main\lab2")
BIN = ROOT / "out" / "build" / "x64-Release" / "matrix_mul.exe"
DATA_DIR = ROOT / "data"
DATA_DIR.mkdir(exist_ok=True)

SIZES = [200, 400, 800, 1200, 1600, 2000]
THREADS = [1, 2, 4, 8]


def generate_matrix(path, N):
    matrix = np.random.rand(N, N) * 10
    with open(path, 'w') as f:
        f.write(f"{N}\n")
        for row in matrix:
            f.write(" ".join(map(str, row)) + "\n")


def verify(fileA, fileB, fileC):
    A = np.loadtxt(fileA, skiprows=1)
    B = np.loadtxt(fileB, skiprows=1)
    C_cpp = np.loadtxt(fileC, skiprows=1)
    C_numpy = A @ B
    diff = np.max(np.abs(C_cpp - C_numpy))
    ok = np.allclose(C_cpp, C_numpy, atol=1e-3)
    print(f"  max abs diff = {diff:.3e} -> {'OK' if ok else 'FAIL'}")
    return ok


def run_one(fileA, fileB, fileC, threads):
    result = subprocess.run(
        [str(BIN), str(fileA), str(fileB), str(fileC), str(threads)],
        capture_output=True, text=True
    )
    if result.returncode != 0:
        print("Ошибка запуска:", result.stdout, result.stderr)
        return None
    for line in result.stdout.split("\n"):
        if "time_us=" in line:
            # формат: N=800 threads=4 time_us=757367 ops=... GFLOPS=...
            parts = dict(p.split("=") for p in line.split() if "=" in p)
            return float(parts["time_us"])
    print("Не найден time_us в выводе:", result.stdout)
    return None


def benchmark():
    results = {}  # (N, T) -> time_us

    for N in SIZES:
        fileA = DATA_DIR / f"mat_A_{N}.txt"
        fileB = DATA_DIR / f"mat_B_{N}.txt"
        print(f"\n=== N={N} ===")
        generate_matrix(fileA, N)
        generate_matrix(fileB, N)

        for T in THREADS:
            fileC = DATA_DIR / f"mat_C_{N}_{T}.txt"
            t = run_one(fileA, fileB, fileC, T)
            if t is None:
                return results
            results[(N, T)] = t
            print(f"  T={T}: {t:.0f} мкс")

            # верификация на первом потоке и на максимальном
            if T in (1, THREADS[-1]):
                verify(fileA, fileB, fileC)

    return results


def print_table(results):
    print("\n=== Таблица времени (мкс) ===")
    header = "N".ljust(6) + "".join(f"T={t}".ljust(12) for t in THREADS)
    print(header)
    for N in SIZES:
        row = str(N).ljust(6)
        for T in THREADS:
            row += f"{results.get((N, T), 0):.0f}".ljust(12)
        print(row)

    print("\n=== Ускорение S = T1 / TT ===")
    print(header)
    for N in SIZES:
        t1 = results.get((N, 1))
        row = str(N).ljust(6)
        for T in THREADS:
            tt = results.get((N, T))
            s = t1 / tt if t1 and tt else 0
            row += f"{s:.2f}".ljust(12)
        print(row)


def plots(results):
    # 1. Время от N при разных T
    plt.figure()
    for T in THREADS:
        ys = [results.get((N, T), np.nan) / 1000 for N in SIZES]
        plt.plot(SIZES, ys, 'o-', label=f'T={T}')
    plt.xlabel('Размер N')
    plt.ylabel('Время (мс)')
    plt.title('Время умножения матриц от размера')
    plt.grid(True)
    plt.legend()
    plt.savefig(ROOT / "time_vs_N.png")
    plt.close()

    # 2. Ускорение от числа потоков при разных N
    plt.figure()
    for N in SIZES:
        t1 = results.get((N, 1))
        if not t1:
            continue
        ys = [t1 / results.get((N, T), np.nan) for T in THREADS]
        plt.plot(THREADS, ys, 'o-', label=f'N={N}')
    plt.xlabel('Число потоков')
    plt.ylabel('Ускорение S')
    plt.title('Ускорение от числа потоков')
    plt.grid(True)
    plt.legend()
    plt.savefig(ROOT / "speedup_vs_threads.png")
    plt.close()
    print(f"\nГрафики сохранены: {ROOT / 'time_vs_N.png'}, {ROOT / 'speedup_vs_threads.png'}")


if __name__ == "__main__":
    results = benchmark()
    if results:
        print_table(results)
        plots(results)