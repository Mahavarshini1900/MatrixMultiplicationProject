"""Create the three Performance Evaluation I charts from measured CSV data."""

import csv
from pathlib import Path

import matplotlib

# Save charts to files without opening a GUI window.
matplotlib.use("Agg")
import matplotlib.pyplot as plt


def plot_chart(rows, direct_column, strassen_column, hybrid_column, title, ylabel,
               output_path, note=""):
    """Plot three measured series and save both PNG and PDF versions."""
    sizes = [row["n"] for row in rows]
    direct = [row[direct_column] for row in rows]
    strassen = [row[strassen_column] for row in rows]
    hybrid = [row[hybrid_column] for row in rows]

    if any(value <= 0 for value in sizes + direct + strassen + hybrid):
        raise ValueError("Log-log charts require positive plotted values.")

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
    # Label the actual tested dimensions rather than displaying powers of two.
    ax.set_xticks(sizes, labels=[str(n) for n in sizes])
    ax.set_title(title, fontsize=15, pad=14)
    ax.set_xlabel("Matrix size n", fontsize=11)
    ax.set_ylabel(ylabel, fontsize=11)
    ax.grid(True, which="major", alpha=0.3)
    ax.legend()

    if note:
        fig.text(0.5, 0.025, note, ha="center", fontsize=9)
        fig.tight_layout(rect=(0, 0.1, 1, 1))
    else:
        fig.tight_layout()

    for extension in ("png", "pdf"):
        filename = output_path.with_suffix("." + extension)
        fig.savefig(filename, dpi=300, bbox_inches="tight")
        print("Saved", filename)
    plt.close(fig)


def main():
    # Resolve paths relative to this script, even when run from another folder.
    project_dir = Path(__file__).resolve().parent
    csv_path = project_dir / "results" / "operation_counts_hybrid.csv"
    with csv_path.open(newline="", encoding="utf-8") as csv_file:
        rows = [
            {column: int(value) for column, value in row.items()}
            for row in csv.DictReader(csv_file)
        ]

    plots_dir = project_dir / "results" / "plots"
    plots_dir.mkdir(parents=True, exist_ok=True)

    # Only this chart omits n = 1. The original rows and CSV stay unchanged.
    addition_rows = [row for row in rows if row["n"] != 1]
    plot_chart(
        addition_rows, "direct_add_sub", "strassen_add_sub", "hybrid_add_sub",
        "Additions/Subtractions vs Matrix Size",
        "Number of additions/subtractions",
        plots_dir / "additions_subtractions",
        note="n = 1 is omitted because all three algorithms perform\n"
             "0 additions/subtractions and log(0) is undefined.",
    )
    plot_chart(
        rows, "direct_mult", "strassen_mult", "hybrid_mult",
        "Multiplications vs Matrix Size", "Number of multiplications",
        plots_dir / "multiplications",
    )
    plot_chart(
        rows, "direct_total", "strassen_total", "hybrid_total",
        "Total Operations vs Matrix Size", "Total arithmetic operations",
        plots_dir / "total_operations",
    )


if __name__ == "__main__":
    main()
