# C Sc 70010 – Matrix Multiplication Project

This project compares Direct matrix multiplication and Strassen's algorithm in C++. I also implemented Hybrid Strassen and two padding methods for matrices whose sizes are not powers of two.

The main program is in `main.cpp`. The report and testing instructions are in `submission/`, and the experimental results and plots are in `results/`.

## Try it in a browser

The [interactive website](https://mahavarshini1900.github.io/MatrixMultiplicationProject/) lets you enter two matrices or load a project-format text file, choose a method, and see the product, operation counts, and wall-clock time. It also has browser versions of the operation-count and runtime tables, a Hybrid cutoff sweep, arbitrary-size correctness examples, and the Extension II performance families. You can download each browser table as a CSV. The website calls the same C++ algorithms as the console program. It accepts sizes up to 128 and positive entries from 1 to 1000; Pure Strassen and Hybrid Strassen require a power-of-two size. Browser experiments have smaller practical limits and may give different times from the saved Mac results in the report.

## Build and run

The program uses C++17. I compiled it on macOS using Apple Clang.

From the project directory:

```bash
clang++ -std=c++17 -O2 -Wall -Wextra -pedantic main.cpp -o main_release
./main_release
```

## Program options

```text
1  Interactive matrix input
2  Read matrices from a file
3  Operation counting
4  Wall-clock runtime comparison
5  Hybrid Strassen
6  Arbitrary-size matrix multiplication
0  Exit
```

Options 1 and 2 use power-of-two matrix sizes. Option 6 supports other positive sizes using the padding methods.

## Input examples

For interactive input, choose option 1 and enter the matrix size followed by the entries of A and B.

For example, choose option 1 and enter these numbers when prompted. The first line is `n`, the next two rows are A, and the last two rows are B:

```text
2
1 2
3 4
5 6
7 8
```

The product is:

```text
19 22
43 50
```

For file input, choose option 2 and enter a filename such as `input_2x2.txt`. The file contains the matrix size, followed by the rows of A and B. Other examples are included in `input_4x4.txt` and `input_16x16.txt`.

## Tests and results

Run the correctness tests using:

```bash
./main_release --tests
```

The program also includes correctness examples for arbitrary matrix sizes 3, 5, 7, and 9 under option 6.

The operation-count and runtime tables are saved as CSV files in `results/`. The charts are in `results/plots/`.

To recreate the plots, use Python 3 with Matplotlib:

```bash
python3 plot_operation_counts.py
python3 plot_runtime.py
python3 plot_arbitrary_n.py
```

The timing experiments use the optimized Release build. Running an experiment again may overwrite its saved CSV file.

## GitHub Codespaces

The program can also be compiled and run in a GitHub Codespace using a C++17 compiler.

Runtime measurements from Codespaces should not be compared directly with the saved measurements from my Mac.
