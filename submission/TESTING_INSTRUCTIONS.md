# Testing instructions

From the project root on macOS with Xcode Command Line Tools selected, build with Apple clang++:

```sh
clang++ -std=c++17 -O2 -Wall -Wextra -pedantic main.cpp -o main_release
./main_release
```

Menu: **1** interactive power-of-two input; **2** power-of-two data file; **3** operation counts; **4** runtime; **5** Hybrid cutoff/comparison; **6** arbitrary-size extension; **0** exit.

For a quick interactive test, choose **1**, enter `2`, then type the rows of A and B from `input_2x2.txt` (leave out the first line, which is the size). The result should be `19 22` and `43 50`. For file input, choose **2** and enter `input_2x2.txt` or `input_4x4.txt`. Each file has n on the first line, followed by n rows of A and n rows of B. Values may be separated by spaces or newlines.

For an arbitrary-size example, choose **6 → 4**, enter `3`, then a 3×3 A and B. Choose **6 → 1** to see built-in n = 3, 5, 7, and 9 examples. **6 → 5** reads an arbitrary-size input file. The normal menu options 1 and 2 require n to be a power of two.

For n ≤ 8, A, B, and C print in the terminal. To test file output, choose **2** and enter `input_16x16.txt`. When asked for an output filename, enter a name such as `output_16x16.txt`. The file will contain only C, one row per line.

Run saved correctness tests with `./main_release --tests`. Menu **3** asks for a largest power-of-two n and writes operation-count CSVs. Menu **4** does the same for measured runtime; start with a small n (for example 64) because pure Strassen is slow at large n. Menu **5** sweeps Hybrid cutoffs and writes Hybrid comparison CSVs. Menu **6 → 2** runs the arbitrary-size family experiment. **Running experiments again can overwrite their CSVs; the included final results are already saved.**

The saved CSVs are in `results/`, and the charts are in `results/plots/`. To remake the charts from the CSVs, run `python3 plot_operation_counts.py`, `python3 plot_runtime.py`, and `python3 plot_arbitrary_n.py` from the project root (requires Matplotlib).
