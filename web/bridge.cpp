#include <algorithm>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

using Matrix = std::vector<std::vector<long long>>;

bool isPowerOfTwo(int n);
bool matricesEqual(const Matrix& X, const Matrix& Y);
Matrix directMultiply(const Matrix& A, const Matrix& B,
                      long long& multiplications, long long& additions);
Matrix strassenMultiply(const Matrix& A, const Matrix& B,
                        long long& multiplications, long long& additionsSubtractions);
Matrix hybridMultiply(const Matrix& A, const Matrix& B,
                      long long& multiplications, long long& additionsSubtractions,
                      int cutoffN);
Matrix strassenWholePadding(const Matrix& A, const Matrix& B,
                            long long& multiplications, long long& additionsSubtractions);
Matrix strassenOddPadding(const Matrix& A, const Matrix& B,
                          long long& multiplications, long long& additionsSubtractions);
Matrix directMultiplyRuntime(const Matrix& A, const Matrix& B);
Matrix strassenMultiplyRuntime(const Matrix& A, const Matrix& B);
Matrix hybridMultiplyRuntime(const Matrix& A, const Matrix& B, int cutoffN);
Matrix strassenWholePaddingRuntime(const Matrix& A, const Matrix& B);
Matrix strassenOddPaddingRuntime(const Matrix& A, const Matrix& B);
int chooseRuntimeRepetitions(const Matrix& A, const Matrix& B);
double measureRuntimeBatch(const Matrix& A, const Matrix& B,
                           int repetitions, bool useStrassen);
double measureHybridBatch(const Matrix& A, const Matrix& B,
                          int repetitions, int cutoffN);
Matrix arbitraryExample(int n, bool first);
int nextPowerOfTwo(int n);
Matrix arbitraryRuntimeMethod(const Matrix& A, const Matrix& B, int method);
double measureArbitraryBatch(const Matrix& A, const Matrix& B,
                             int method, int repetitions);

bool readMatrices(const char* input, int method, Matrix& A, Matrix& B,
                  std::string& error) {
    if (input == nullptr || method < 0 || method > 4) {
        error = "Invalid request.";
        return false;
    }

    std::istringstream in(input);
    int n = 0;
    if (!(in >> n) || n < 1 || n > 128) {
        error = "Choose a matrix size from 1 to 128.";
        return false;
    }
    if ((method == 1 || method == 2) && !isPowerOfTwo(n)) {
        error = "Pure Strassen and Hybrid need a power-of-two size. Try a padding method.";
        return false;
    }

    A.assign(n, std::vector<long long>(n));
    B.assign(n, std::vector<long long>(n));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (!(in >> A[i][j]) || A[i][j] < 1 || A[i][j] > 1000) {
                error = "Matrix A must have n × n values from 1 to 1000.";
                return false;
            }
        }
    }
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (!(in >> B[i][j]) || B[i][j] < 1 || B[i][j] > 1000) {
                error = "Matrix B must have n × n values from 1 to 1000.";
                return false;
            }
        }
    }
    std::string extra;
    if (in >> extra) {
        error = "Remove extra values after matrix B.";
        return false;
    }
    return true;
}

Matrix runtimeMethod(const Matrix& A, const Matrix& B, int method) {
    if (method == 0) return directMultiplyRuntime(A, B);
    if (method == 1) return strassenMultiplyRuntime(A, B);
    if (method == 2) return hybridMultiplyRuntime(A, B, 64);
    if (method == 3) return strassenWholePaddingRuntime(A, B);
    return strassenOddPaddingRuntime(A, B);
}

// The browser sends n, then A, then B. The reply lasts until the next call.
extern "C" const char* multiply_matrices(const char* input, int method) {
    static std::string reply;
    Matrix A, B;
    std::string error;
    if (!readMatrices(input, method, A, B, error)) {
        reply = "{\"error\":\"" + error + "\"}";
        return reply.c_str();
    }
    int n = static_cast<int>(A.size());

    long long multiplications = 0;
    long long additionsSubtractions = 0;
    Matrix C;
    if (method == 0) {
        C = directMultiply(A, B, multiplications, additionsSubtractions);
    } else if (method == 1) {
        C = strassenMultiply(A, B, multiplications, additionsSubtractions);
    } else if (method == 2) {
        C = hybridMultiply(A, B, multiplications, additionsSubtractions, 64);
    } else if (method == 3) {
        C = strassenWholePadding(A, B, multiplications, additionsSubtractions);
    } else {
        C = strassenOddPadding(A, B, multiplications, additionsSubtractions);
    }

    bool matchesDirect = true;
    if (method != 0) {
        long long directMult = 0;
        long long directAdd = 0;
        Matrix directC = directMultiply(A, B, directMult, directAdd);
        matchesDirect = matricesEqual(C, directC);
    }

    std::ostringstream out;
    out << "{\"n\":" << n
        << ",\"multiplications\":" << multiplications
        << ",\"additionsSubtractions\":" << additionsSubtractions
        << ",\"matchesDirect\":" << (matchesDirect ? "true" : "false")
        << ",\"rows\":[";
    for (int i = 0; i < n; i++) {
        if (i > 0) out << ',';
        out << '[';
        for (int j = 0; j < n; j++) {
            if (j > 0) out << ',';
            out << C[i][j];
        }
        out << ']';
    }
    out << "]}";
    reply = out.str();
    return reply.c_str();
}

// Only the uncounted multiplication loop is between the clock readings.
extern "C" const char* measure_matrices(const char* input, int method) {
    static std::string reply;
    Matrix A, B;
    std::string error;
    if (!readMatrices(input, method, A, B, error)) {
        reply = "{\"error\":\"" + error + "\"}";
        return reply.c_str();
    }

    Matrix warm = runtimeMethod(A, B, method);
    int repetitions = 1;
    double seconds = 0;
    Matrix result;
    while (true) {
        volatile long long sink = 0;
        auto start = std::chrono::steady_clock::now();
        for (int i = 0; i < repetitions; i++) {
            result = runtimeMethod(A, B, method);
            sink = result[0][0];
        }
        auto end = std::chrono::steady_clock::now();
        seconds = std::chrono::duration<double>(end - start).count();
        if (sink != warm[0][0] || !matricesEqual(result, warm)) {
            reply = "{\"error\":\"The timed result did not match the warm-up result.\"}";
            return reply.c_str();
        }
        if (seconds >= 0.05 || repetitions >= 100000 || seconds * 2 > 1.0) {
            break;
        }
        repetitions *= 2;
    }
    std::ostringstream out;
    out << "{\"seconds\":" << seconds / repetitions
        << ",\"repetitions\":" << repetitions << "}";
    reply = out.str();
    return reply.c_str();
}

// Browser experiments use fresh all-ones matrices, like the console experiments.
// 0: counts, 1: runtime, 2: Hybrid cutoffs, 3: arbitrary examples,
// 4: arbitrary-size performance for one chosen size family.
extern "C" const char* run_experiment(int kind, int maxN) {
    static std::string reply;
    if (kind < 0 || kind > 4 ||
        (kind <= 2 && (!isPowerOfTwo(maxN) || maxN > 128)) ||
        (kind == 1 && maxN > 64) ||
        (kind == 2 && maxN < 16) ||
        (kind == 4 && (maxN < 0 || maxN > 2))) {
        reply = "{\"error\":\"Choose an allowed size or size family for this experiment.\"}";
        return reply.c_str();
    }

    std::ostringstream out;
    out << std::setprecision(12) << "{\"rows\":[";
    bool first = true;
    if (kind == 0) {
        for (int n = 1; n <= maxN; n *= 2) {
            Matrix A(n, std::vector<long long>(n, 1));
            Matrix B = A;
            long long dm = 0, da = 0, sm = 0, sa = 0, hm = 0, ha = 0;
            Matrix direct = directMultiply(A, B, dm, da);
            Matrix strassen = strassenMultiply(A, B, sm, sa);
            Matrix hybrid = hybridMultiply(A, B, hm, ha, 64);
            if (!matricesEqual(direct, strassen) || !matricesEqual(direct, hybrid) ||
                dm != static_cast<long long>(n) * n * n ||
                da != static_cast<long long>(n) * n * (n - 1)) {
                reply = "{\"error\":\"An operation count or product check failed.\"}";
                return reply.c_str();
            }
            if (!first) out << ',';
            out << '[' << n << ',' << dm << ',' << da << ','
                << sm << ',' << sa << ',' << hm << ',' << ha << ']';
            first = false;
        }
    } else if (kind == 1) {
        for (int n = 1; n <= maxN; n *= 2) {
            Matrix A(n, std::vector<long long>(n, 1));
            Matrix B = A;
            int repetitions = chooseRuntimeRepetitions(A, B);
            if (repetitions == 0) {
                reply = "{\"error\":\"A result check failed while setting up timing.\"}";
                return reply.c_str();
            }
            double direct = measureRuntimeBatch(A, B, repetitions, false);
            double strassen = measureRuntimeBatch(A, B, repetitions, true);
            double hybrid = measureHybridBatch(A, B, repetitions, 64);
            if (direct < 0 || strassen < 0 || hybrid < 0) {
                reply = "{\"error\":\"A timed result did not match the expected product.\"}";
                return reply.c_str();
            }
            if (!first) out << ',';
            out << '[' << n << ',' << repetitions << ','
                << direct / repetitions << ',' << strassen / repetitions
                << ',' << hybrid / repetitions << ']';
            first = false;
        }
    } else if (kind == 2) {
        Matrix A(maxN, std::vector<long long>(maxN, 1));
        Matrix B = A;
        Matrix direct = directMultiplyRuntime(A, B);
        for (int cutoff = 2; cutoff <= maxN; cutoff *= 2) {
            Matrix warm = hybridMultiplyRuntime(A, B, cutoff);
            if (!matricesEqual(warm, direct)) {
                reply = "{\"error\":\"The Hybrid result did not match Direct before timing.\"}";
                return reply.c_str();
            }
            int repetitions = 1;
            double batchSeconds = 0;
            while (true) {
                batchSeconds = measureHybridBatch(A, B, repetitions, cutoff);
                if (batchSeconds < 0) {
                    reply = "{\"error\":\"The timed Hybrid result did not match the expected product.\"}";
                    return reply.c_str();
                }
                if (batchSeconds >= 0.02 || repetitions >= 65536 ||
                    batchSeconds * 2 > 0.5) {
                    break;
                }
                repetitions *= 2;
            }
            double seconds = measureHybridBatch(A, B, repetitions, cutoff);
            if (seconds < 0) {
                reply = "{\"error\":\"The timed Hybrid result did not match the expected product.\"}";
                return reply.c_str();
            }
            if (seconds == 0) {
                reply = "{\"error\":\"The browser clock could not measure the Hybrid time after repeated runs.\"}";
                return reply.c_str();
            }
            if (!first) out << ',';
            out << '[' << cutoff << ',' << repetitions << ','
                << seconds / repetitions << ']';
            first = false;
        }
    } else if (kind == 3) {
        for (int n : {3, 5, 7, 9}) {
            Matrix A = arbitraryExample(n, true);
            Matrix B = arbitraryExample(n, false);
            long long dm = 0, da = 0, wm = 0, wa = 0, om = 0, oa = 0;
            Matrix direct = directMultiply(A, B, dm, da);
            Matrix whole = strassenWholePadding(A, B, wm, wa);
            Matrix odd = strassenOddPadding(A, B, om, oa);
            if (!matricesEqual(direct, whole) || !matricesEqual(direct, odd)) {
                reply = "{\"error\":\"A padding result did not match Direct multiplication.\"}";
                return reply.c_str();
            }
            if (!first) out << ',';
            out << '[' << n << ',' << nextPowerOfTwo(n) << ','
                << dm << ',' << da << ',' << wm << ',' << wa
                << ',' << om << ',' << oa << ']';
            first = false;
        }
    } else {
        const std::vector<std::vector<int>> sizes = {
            {3, 5, 9, 17, 33}, {3, 7, 15, 31}, {3, 6, 12, 24, 48}
        };
        int family = maxN;
        for (int n : sizes[family]) {
            Matrix A(n, std::vector<long long>(n, 1));
            Matrix B = A;
            long long mult[3] = {0, 0, 0};
            long long add[3] = {0, 0, 0};
            Matrix products[3] = {
                directMultiply(A, B, mult[0], add[0]),
                strassenWholePadding(A, B, mult[1], add[1]),
                strassenOddPadding(A, B, mult[2], add[2])
            };
            if (!matricesEqual(products[0], products[1]) ||
                !matricesEqual(products[0], products[2])) {
                reply = "{\"error\":\"A padding result did not match Direct multiplication.\"}";
                return reply.c_str();
            }
            for (int method = 0; method < 3; method++) {
                Matrix warm = arbitraryRuntimeMethod(A, B, method);
                if (!matricesEqual(warm, products[method])) {
                    reply = "{\"error\":\"A timed padding result did not match the expected product.\"}";
                    return reply.c_str();
                }
            }
            int repetitions = 1;
            while (true) {
                double batch[3];
                for (int method = 0; method < 3; method++) {
                    batch[method] = measureArbitraryBatch(A, B, method, repetitions);
                }
            if (batch[0] < 0 || batch[1] < 0 || batch[2] < 0) {
                    reply = "{\"error\":\"A timed padding result did not match the expected product.\"}";
                    return reply.c_str();
                }
                double fastest = std::min(batch[0], std::min(batch[1], batch[2]));
                double slowest = std::max(batch[0], std::max(batch[1], batch[2]));
                if (fastest >= 0.01 || repetitions >= 100000 || slowest * 2 > 0.5) {
                    break;
                }
                repetitions *= 2;
            }
            double seconds[3];
            for (int method = 0; method < 3; method++) {
                seconds[method] = measureArbitraryBatch(A, B, method, repetitions);
                if (seconds[method] < 0) {
                    reply = "{\"error\":\"A timed padding result did not match the expected product.\"}";
                    return reply.c_str();
                }
            }
            if (!first) out << ',';
            out << '[' << family << ',' << n << ',' << repetitions
                << ',' << mult[0] << ',' << add[0]
                << ',' << mult[1] << ',' << add[1]
                << ',' << mult[2] << ',' << add[2]
                << ',' << seconds[0] / repetitions
                << ',' << seconds[1] / repetitions
                << ',' << seconds[2] / repetitions << ']';
            first = false;
        }
    }
    out << "]}";
    reply = out.str();
    return reply.c_str();
}
