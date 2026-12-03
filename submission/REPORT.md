# C Sc 70010 Matrix Multiplication Project

## Project goal

I implemented Direct matrix multiplication and Strassen's algorithm for square matrices. The program accepts interactive or file input, checks that both methods agree, and records operation counts and wall-clock times. I also implemented a Hybrid cutoff and two ways to use Strassen when n is not a power of two.

## Direct multiplication

For each result entry, Direct computes the first product and then adds the remaining n−1 products. It therefore performs exactly n³ scalar multiplications and n²(n−1) scalar additions. Its running time is Θ(n³).

## Strassen multiplication

Strassen splits each matrix into four blocks and uses seven recursive block products instead of the ordinary eight. It performs ten block additions/subtractions to form those products and eight more to reconstruct the result. The base case multiplies two 1×1 matrices. Its arithmetic recurrence is T(n) = 7T(n/2) + 18(n/2)², giving Θ(n^(log₂7)), approximately Θ(n^2.807).

## Input and output

The main menu accepts n = 2^k interactively or from a data file. An input has n, then n rows of A, then n rows of B. Small results show A, B, and C; large results are written to a file. Extension II adds interactive and file input for arbitrary positive n.

## Performance Evaluation I

I counted arithmetic operations actually executed on all-ones matrices. At n = 512, Direct used **268,173,312** total operations and pure Strassen used **280,902,385**. At n = 1024, Direct used **2,146,435,072** and pure Strassen used **1,971,035,287**. Thus the measured total-operation crossover is between these tested sizes. The full counts and three comparison charts are in the attached tables and figures.

## Performance Evaluation II

I timed counter-free versions with `std::chrono::steady_clock`, using the same all-ones inputs and Release flags. Small cases used repeated multiplications; the table reports batch time divided by repetitions. At n = 1024, the saved averages were about **1.307 s** for Direct and **94.057 s** for pure Strassen. In these tests, pure Strassen never beat Direct in runtime through n = 1024. Recursion, block copying, allocations, and temporary matrices help explain the difference between arithmetic counts and elapsed time. These results describe this implementation and test machine, not a universal crossover.

## Hybrid extension

Hybrid Strassen switches to Direct multiplication when a recursive block reaches the selected cutoff. A sweep at n = 512 tested cutoffs 2 through 256; **64** was fastest in the original sweep and in three later sweeps. At n = 1024, the saved Hybrid average was about **0.255 s**, faster than both Direct and pure Strassen under these test conditions. The cutoff is an empirical choice for Hybrid, separate from the Direct-versus-pure-Strassen operation-count crossover. The Hybrid runtime column was measured in a later run using the saved Direct/Strassen repetition counts; small timing differences should be interpreted cautiously.

## Arbitrary-n extension

One method pads the whole input to the next power of two before applying Strassen. The other pads by one row and column only when a recursive problem has odd size. Both crop the answer back to n×n. Direct and both methods agreed for the tested examples, including n = 3, 5, 7, and 9. In the tested families, local odd-size padding often used fewer arithmetic operations than whole padding, but the faster runtime method depended on n. Operations on padded zeros were counted because the implementation executed them.

## Main observations

Fewer arithmetic operations did not always mean less wall-clock time. Hybrid reduced the costly small recursive calls, while padding could add work for non-power-of-two sizes. The observed rankings depend on the matrix sizes, code, compiler, and machine tested.

## AI assistance

AI tools assisted with implementation, debugging, benchmark setup, plotting, testing, and project organization. They also helped draft this report. Before submission, I will confirm which experiments I personally ran and describe my own verification accurately. I am responsible for understanding and explaining the submitted code and results.

## Test environment

The saved Mac runtime experiment used Apple clang++ 21, C++17, `-O2`, and `std::chrono::steady_clock` on arm64 macOS. The build command is in `TESTING_INSTRUCTIONS.md`. The existing `results/runtime_environment.txt` is an earlier snapshot that mentions a final n = 256 run; the current saved runtime CSV extends through n = 1024. Refer to the CSV for the actual range and confirm the environment of the later run before describing all timings as one session.
