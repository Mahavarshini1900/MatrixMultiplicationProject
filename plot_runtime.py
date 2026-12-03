"""Plot measured average wall-clock times from Performance Evaluation II."""

import csv
from pathlib import Path

import matplotlib

matplotlib.use("Agg")  # Save files without opening a GUI window.
import matplotlib.pyplot as plt


def main():
    project_dir = Path(__file__).resolve().parent
    csv_path = project_dir / "results" / "runtime_hybrid.csv"
    with csv_path.open(newline="", encoding="utf-8") as csv_file:
        rows = list(csv.DictReader(csv_file))

    sizes = [int(row["n"]) for row in rows]
    direct = [float(row["direct_seconds"]) for row in rows]
    strassen = [float(row["strassen_seconds"]) for row in rows]
    hybrid = [float(row["hybrid_seconds"]) for row in rows]
    if not rows or any(value <= 0 for value in sizes + direct + strassen + hybrid):
        raise ValueError("A log-log runtime chart needs positive measured values.")

    fig, ax = plt.subplots(figsize=(9, 5.5))
    ax.plot(sizes, direct, label="Direct", color="#0072B2",
            marker="o", markersize=6, linewidth=2)
    ax.plot(sizes, strassen, label="Strassen", color="#D55E00",
            marker="s", markersize=7, markerfacecolor="none",
            linestyle="--", linewidth=2)
    ax.plot(sizes, hybrid, label="Hybrid", color="#009E73",
            marker="^", markersize=6, linewidth=2)
    ax.set_xscale("log", base=2)
    ax.set_yscale("log")
    ax.set_xticks(sizes, labels=[str(n) for n in sizes])
    ax.set_title("Wall-Clock Runtime vs Matrix Size", fontsize=15, pad=14)
    ax.set_xlabel("Matrix size n", fontsize=11)
    ax.set_ylabel("Average runtime (seconds)", fontsize=11)
    ax.grid(True, which="major", alpha=0.3)
    ax.legend()
    fig.tight_layout()

    plots_dir = project_dir / "results" / "plots"
    plots_dir.mkdir(parents=True, exist_ok=True)
    for extension in ("png", "pdf"):
        filename = plots_dir / ("runtime_comparison." + extension)
        fig.savefig(filename, dpi=300, bbox_inches="tight")
        print("Saved", filename)
    plt.close(fig)


if __name__ == "__main__":
    main()
