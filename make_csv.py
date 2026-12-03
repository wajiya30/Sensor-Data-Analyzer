import csv
import re
import subprocess

SEQ_BIN = "./phase1_seq"
PAR_BIN = "./phase2_threads"
SIZES = [1000000, 10000000, 50000000]
THREADS = [2, 4, 8]
THRESHOLD = 70

def get_ms(cmd, pattern):
    out = subprocess.check_output(cmd, text=True)
    m = re.search(pattern, out)
    if not m:
        raise RuntimeError(f"Could not parse output:\n{out}")
    return float(m.group(1))

with open("performance_results.csv", "w", newline="") as f:
    w = csv.writer(f)
    w.writerow(["Size", "Threads", "Seq_ms", "Par_ms", "Speedup", "Efficiency"])
    for size in SIZES:
        seq = get_ms([SEQ_BIN, str(size), str(THRESHOLD)], r"Sequential execution time:\s*([0-9.]+)\s*ms")
        for t in THREADS:
            par = get_ms([PAR_BIN, str(size), str(THRESHOLD), str(t)], r"Parallel execution time:\s*([0-9.]+)\s*ms")
            spd = seq / par if par > 0 else 0.0
            eff = (spd / t) * 100.0
            w.writerow([size, t, round(seq, 4), round(par, 4), round(spd, 4), round(eff, 2)])

print("Wrote performance_results.csv")
