"""Plot Extension II measured results, one chart per family and metric."""
import csv
from pathlib import Path

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

ROOT = Path(__file__).resolve().parent
PLOTS = ROOT / "results" / "plots"
PLOTS.mkdir(parents=True, exist_ok=True)
FAMILIES = {"2^k+1": "plus_one", "2^(k+1)-1": "minus_one", "3*2^(k-1)": "three_halves"}
METHODS = {"Direct": "#0072B2", "Whole": "#D55E00", "Odd": "#009E73"}

for source, column, title, suffix in (
    ("arbitrary_n_counts.csv", "total", "Total arithmetic operations", "total"),
    ("arbitrary_n_runtime.csv", "seconds", "Average runtime (seconds)", "runtime"),
):
    with (ROOT / "results" / source).open(newline="") as file:
        rows = list(csv.DictReader(file))
    for family, label in FAMILIES.items():
        fig, ax = plt.subplots(figsize=(8, 5))
        for method, color in METHODS.items():
            selected = [row for row in rows if row["family"] == family and row["method"] == method]
            sizes = [int(row["n"]) for row in selected]
            values = [float(row[column]) for row in selected]
            ax.plot(sizes, values, marker="o", color=color, label=method)
        ax.set_yscale("log")
        ax.set_xticks(sizes)
        ax.set_xlabel("Matrix size n")
        ax.set_ylabel(title)
        ax.set_title(f"{title}: {family}")
        ax.grid(True, alpha=0.3)
        ax.legend()
        fig.tight_layout()
        for extension in ("png", "pdf"):
            fig.savefig(PLOTS / f"arbitrary_{label}_{suffix}.{extension}", dpi=300)
        plt.close(fig)
