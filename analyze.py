import subprocess
import re

SEQ_BIN = "./phase1_seq"
PAR_BIN = "./phase2_threads"

SIZES = [1000000, 10000000, 50000000]
THREADS = [2, 4, 8]
THRESHOLD = 70


def run_seq(size: int) -> float:
    out = subprocess.check_output([SEQ_BIN, str(size), str(THRESHOLD)], text=True)
    m = re.search(r"Sequential execution time:\s*([0-9.]+)\s*ms", out)
    if not m:
        raise RuntimeError(f"Could not parse sequential time from:\n{out}")
    return float(m.group(1))


def run_par(size: int, threads: int) -> float:
    out = subprocess.check_output(
        [PAR_BIN, str(size), str(THRESHOLD), str(threads)], text=True
    )
    m = re.search(r"Parallel execution time:\s*([0-9.]+)\s*ms", out)
    if not m:
        raise RuntimeError(f"Could not parse parallel time from:\n{out}")
    return float(m.group(1))


def main():
    header = (
        f"{'Size':>8} | {'Threads':>7} | {'Seq (ms)':>8} | "
        f"{'Par (ms)':>8} | {'Speedup':>7} | {'Efficiency':>10}"
    )
    print(header)
    print("-" * len(header))

    for size in SIZES:
        seq_ms = run_seq(size)
        for t in THREADS:
            par_ms = run_par(size, t)
            speedup = seq_ms / par_ms if par_ms > 0 else 0.0
            efficiency = (speedup / t) * 100.0
            print(
                f"{size:8d} | {t:7d} | {seq_ms:8.4f} | "
                f"{par_ms:8.4f} | {speedup:6.2f}x | {efficiency:9.1f}%"
            )


if __name__ == "__main__":
    main()
