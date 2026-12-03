# C Sc 70010 - Matrix Multiplication Project

C++17 program using Apple's `clang++` from Xcode. Python 3 and Matplotlib are used only to make plots.

Implements Direct multiplication, pure Strassen, Hybrid Strassen, and two zero-padding approaches for arbitrary positive matrix sizes. See `submission/` for the report, testing instructions, demonstration plan, and tables/charts to send to the professor.

## Build and run

From this project directory:

```sh
clang++ -std=c++17 -O2 -Wall -Wextra -pedantic main.cpp -o main_release
./main_release
```

In Cursor, **Build main.cpp (Release)** uses the same compiler flags. **Run runtime experiment (Release)** in Run and Debug builds and launches the release executable. For timing comparisons, use the Release build.

## Menu and input

1. Interactive input: enter a positive power-of-two `n`, then `n` rows of A and `n` rows of B.
2. Read from data file: enter a filename containing one input in that same format.
3. Performance Evaluation I: measured operation counts for powers of two.
4. Performance Evaluation II: wall-clock times for powers of two. Enter a practical maximum size, such as 64, before attempting larger sizes.
5. Extension I: sweep Hybrid cutoffs and compare the three algorithms.
6. Extension II: view arbitrary-size correctness examples, run its performance experiment, or enter arbitrary-size matrices interactively or from a file.
0. Exit.

For a quick interactive test, choose **1** and enter `2`, followed by these four rows:

```text
1 2
3 4
5 6
7 8
```

The product should be `19 22` and `43 50`.

For a file test, choose **2** and enter `input_2x2.txt`. `input_4x4.txt` is another sample. A complete file has `2n+1` lines: `n`, then the `n` rows of A, then the `n` rows of B. Menu **6 → 4 or 5** accepts arbitrary positive n; the main menu's options 1 and 2 remain the power-of-two interface. Small results print on screen; larger products are written to a filename you choose.

## Tests, results, and plots

Run the saved correctness tests with `./main_release --tests`. Menu **6 → 1** also checks arbitrary sizes and prints the examples for n = 3, 5, 7, and 9.

CSV data and plots are under `results/` and `results/plots/`. The earlier power-of-two CSVs, Hybrid cutoff sweeps, and Extension II family experiments are kept separately. Running a menu experiment again can replace its corresponding CSV, so keep a copy if you need to preserve a particular measurement.

To regenerate charts from the saved CSV files:

```sh
python3 plot_operation_counts.py
python3 plot_runtime.py
python3 plot_arbitrary_n.py
```

These scripts read project-local CSVs and save PNG and PDF figures to `results/plots/`. The additions/subtractions plot omits n = 1 because log(0) is undefined.

## Run in a browser with GitHub Codespaces

After this repository is on GitHub, open its **Code → Codespaces** menu and create a codespace. GitHub's default Linux environment includes C++ tools, so this project needs no special browser version. In the browser terminal, from the project directory, run:

```sh
g++ -std=c++17 -O2 -Wall -Wextra -pedantic main.cpp -o main_release
./main_release
```

Then use menu option 1 or 2. This runs the same C++ source. A Codespace uses a different computer and compiler from the saved Mac experiments, so do not compare its runtime measurements directly with the existing CSVs. The native macOS build above remains the reference for the saved results.
