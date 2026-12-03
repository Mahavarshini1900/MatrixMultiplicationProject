# Final results to include

All files named below are in `submission/tables/` or `submission/charts/`; the originals remain in `results/`. The charts directory contains PDF copies for submission. Matching PNG versions remain in `results/plots/`.

## Core project

- `direct_operation_counts.csv`, `strassen_operation_counts.csv`, `operation_counts_combined.csv` — Direct and Strassen arithmetic counts through n = 1024. Use the combined file as the main table; the two separate files preserve the original per-method tables.
- `runtime_comparison.csv` — Direct and pure Strassen average runtime through n = 1024.
- `additions_subtractions.pdf` — Additions/subtractions versus n. The n = 1 zero values are omitted from the logarithmic plot.
- `multiplications.pdf` — Scalar multiplications versus n.
- `total_operations.pdf` — Total arithmetic operations versus n.
- `runtime_comparison.pdf` — Average wall-clock runtime versus n.

The four power-of-two charts currently show **Direct, Strassen, and Hybrid** together. They also contain the required Direct/Strassen comparison; there is no separate two-curve version to attach.

## Extension I

- `operation_counts_hybrid.csv` — Three-method counts, including additions/subtractions, multiplications, and total.
- `runtime_hybrid.csv` — Three-method average runtimes.
- `hybrid_cutoff_experiment.csv`, `hybrid_cutoff_repeats.csv` — Original and three repeated n = 512 cutoff sweeps. Cutoff 64 was fastest in each.
- The same four power-of-two PDFs above provide the three-curve Hybrid comparison; attach them **once**, not twice.

## Extension II

- `arbitrary_n_counts.csv`, `arbitrary_n_runtime.csv` — Family, size, and method comparisons.
- `arbitrary_plus_one_total.pdf`, `arbitrary_plus_one_runtime.pdf` — Total operations and runtime for 2^k+1.
- `arbitrary_minus_one_total.pdf`, `arbitrary_minus_one_runtime.pdf` — Total operations and runtime for 2^(k+1)−1.
- `arbitrary_three_halves_total.pdf`, `arbitrary_three_halves_runtime.pdf` — Total operations and runtime for 3·2^(k−1).

`runtime_environment.txt` in `results/` is a historical environment note; it has not been copied as a final table because its last paragraph refers to an earlier n = 256 snapshot. Keep it in the repository, and check later-run environment details before quoting it for n = 1024.
