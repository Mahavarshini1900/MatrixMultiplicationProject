# C Sc 70010 - Matrix Multiplication Project

This is my C++17 project comparing ordinary (Direct) matrix multiplication with Strassen's algorithm. I also tested a Hybrid version that switches to Direct multiplication at a chosen size, plus two ways to use Strassen when the matrix size is not a power of two.

The code is in `main.cpp`. My report, testing instructions, and presentation notes are in `submission/`. The measured tables and plots are in `results/`. Python 3 and Matplotlib are needed only if you want to make the plots again.

## Build and run on macOS

I used Apple's `clang++` from Xcode. From the project folder, compile with:

```sh
clang++ -std=c++17 -O2 -Wall -Wextra -pedantic main.cpp -o main_release
```

Then run:

```sh
./main_release
```

In Cursor, the **Build main.cpp (Release)** task uses these same flags. For timing experiments, use the Release build.

## Using the menu

```text
1  Enter matrices interactively (n must be a power of two)
2  Read matrices from a file (n must be a power of two)
3  Count Direct and Strassen operations
4  Measure Direct and Strassen running times
5  Run the Hybrid cutoff experiment and comparisons
6  Test arbitrary-size matrices and the two padding methods
0  Exit
```

For a quick interactive test, choose **1**, enter `2` for the size, then enter A followed by B:

```text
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

For file input, choose **2** and enter `input_2x2.txt`. The file starts with `n`, followed by `n` rows of A and `n` rows of B. `input_4x4.txt` is another example. To enter a size that is **not** a power of two, choose **6**, then **4** for interactive input or **5** for file input. Matrices up to size 8 print on screen; for larger matrices, the program asks where to save the product.

## Tests and saved results

Run the built-in correctness tests with:

```sh
./main_release --tests
```

Menu **6 → 1** also shows correctness examples for sizes 3, 5, 7, and 9. The CSV tables are in `results/`, and the charts are in `results/plots/`. These are saved measurements. Running an experiment again can overwrite its CSV, so make a copy first if you want to keep a particular run. Pure Strassen is slow at large sizes; try a small maximum size before starting a timing experiment.

If you have Matplotlib installed, you can remake the charts from the saved CSVs:

```sh
python3 plot_operation_counts.py
python3 plot_runtime.py
python3 plot_arbitrary_n.py
```

The scripts save PNG and PDF files in `results/plots/`. The additions/subtractions chart leaves out `n = 1` because its count is zero and a logarithmic axis cannot show zero.

## Running it in a browser

The same C++ program can run in a GitHub Codespace. On the repository page, choose **Code → Codespaces → Create codespace**. In its terminal, compile and run with:

```sh
g++ -std=c++17 -O2 -Wall -Wextra -pedantic main.cpp -o main_release
./main_release
```

The repository is private, so another person needs access before they can open it. A Codespace runs on a different machine from my Mac, so I would not compare its timing results directly with the saved Mac results.
