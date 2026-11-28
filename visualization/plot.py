import pandas as pd
import matplotlib.pyplot as plt
from pathlib import Path

DATA = Path("data/results.csv")
OUT = Path("plots")
OUT.mkdir(exist_ok=True)

df = pd.read_csv(DATA)

df["ratio"] = (df["N"] / df["M"]).apply(lambda x: 100 if x > 50 else round(x)).astype(int)

algos_order = ["two_pointers", "binary_search", "exponential", "double_binary"]

for scenario in sorted(df["scenario"].unique()):
    for ratio in sorted(df["ratio"].unique()):
        sub = df[(df["scenario"] == scenario) & (df["ratio"] == ratio)]
        if sub.empty:
            continue

        fig, ax = plt.subplots(figsize=(7, 5))
        for alg in algos_order:
            g = sub[sub["algorithm"] == alg].sort_values("M")
            if g.empty:
                continue
            ax.plot(g["M"], g["time_ns"], marker="o", label=alg)

        ax.set_xscale("log")
        ax.set_yscale("log")
        ax.set_xlabel("M (log scale)")
        ax.set_ylabel("time, ns (log scale)")
        ax.set_title(f"scenario={scenario}, N/M = {ratio}:1")
        ax.grid(True, which="both", alpha=0.3)
        ax.legend()
        fig.tight_layout()

        fname = f"{scenario}_1to{ratio}.png"
        fig.savefig(OUT / fname, dpi=200)
        plt.close(fig)
        print(f"saved plots/{fname}")