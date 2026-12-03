import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import pandas as pd

# Relative paths: run this from the folder that contains performance_results.csv
CSV_PATH = "performance_results.csv"
OUT_PATH = "speedup_efficiency_graphs.png"

df = pd.read_csv(CSV_PATH)
threads = sorted(df["Threads"].unique())

fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(12, 5))

for size, grp in df.groupby("Size"):
    grp = grp.sort_values("Threads")
    ax1.plot(grp["Threads"], grp["Speedup"], marker="o", linewidth=2, label=f"N = {int(size):,}")
    ax2.plot(grp["Threads"], grp["Efficiency"], marker="s", linewidth=2, label=f"N = {int(size):,}")

ax1.plot(threads, threads, linestyle="--", color="gray", label="Ideal Linear")
ax1.set_title("Speedup vs. Number of Threads")
ax1.set_xlabel("Number of Threads")
ax1.set_ylabel("Speedup (T_seq / T_par)")
ax1.set_xticks(threads)
ax1.grid(True, linestyle="--", alpha=0.6)
ax1.legend()

ax2.axhline(100, linestyle="--", color="gray", label="Ideal (100%)")
ax2.set_title("Parallel Efficiency vs. Number of Threads")
ax2.set_xlabel("Number of Threads")
ax2.set_ylabel("Efficiency (%)")
ax2.set_xticks(threads)
ax2.grid(True, linestyle="--", alpha=0.6)
ax2.legend()

plt.tight_layout()
plt.savefig(OUT_PATH, dpi=300)
print(f"Saved graph to {OUT_PATH}")
