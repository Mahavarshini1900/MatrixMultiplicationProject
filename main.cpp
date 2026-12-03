#include <algorithm>
#include <chrono>
#include <fstream>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <system_error>
#include <vector>

using Matrix = std::vector<std::vector<long long>>;

// Matrix helpers and Direct multiplication
const int DISPLAY_LIMIT = 8;

bool isPowerOfTwo(int n) {
    if (n < 1) {
        return false;
    }

    while (n % 2 == 0) {
        n = n / 2;
    }

    return n == 1;
}

void printMatrix(const Matrix& M) {
    for (int i = 0; i < static_cast<int>(M.size()); i++) {
        for (int j = 0; j < static_cast<int>(M[i].size()); j++) {
            std::cout << M[i][j];
            if (j + 1 < static_cast<int>(M[i].size())) {
                std::cout << ' ';
            }
        }
        std::cout << '\n';
    }
}

// Direct / ordinary n x n matrix multiplication.
// Follows the professor's counting model:
//   - first product is assigned to C[i][j] (1 multiplication, 0 additions)
//   - each later term is added in (1 multiplication and 1 addition)
Matrix directMultiply(const Matrix& A, const Matrix& B,
                      long long& multiplications, long long& additions) {
    int n = static_cast<int>(A.size());
    Matrix C(n, std::vector<long long>(n));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            // First product: assign, do not add onto a zero sum.
            C[i][j] = A[i][0] * B[0][j];
            multiplications++;

            for (int k = 1; k < n; k++) {
                C[i][j] = C[i][j] + A[i][k] * B[k][j];
                multiplications++;
                additions++;
            }
        }
    }

    return C;
}

Matrix addMatrix(const Matrix& X, const Matrix& Y, long long& additionsSubtractions) {
    int n = static_cast<int>(X.size());
    Matrix result(n, std::vector<long long>(n));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            result[i][j] = X[i][j] + Y[i][j];
            additionsSubtractions++;
        }
    }

    return result;
}

Matrix subtractMatrix(const Matrix& X, const Matrix& Y, long long& additionsSubtractions) {
    int n = static_cast<int>(X.size());
    Matrix result(n, std::vector<long long>(n));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            result[i][j] = X[i][j] - Y[i][j];
            additionsSubtractions++;
        }
    }

    return result;
}

// Copy an (n/2) x (n/2) block out of M. Copying is not counted as arithmetic.
Matrix getBlock(const Matrix& M, int rowStart, int colStart, int size) {
    Matrix block(size, std::vector<long long>(size));

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            block[i][j] = M[rowStart + i][colStart + j];
        }
    }

    return block;
}

// Copy a block into C. Copying is not counted as arithmetic.
void setBlock(Matrix& C, const Matrix& block, int rowStart, int colStart) {
    int size = static_cast<int>(block.size());

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            C[rowStart + i][colStart + j] = block[i][j];
        }
    }
}

bool matricesEqual(const Matrix& X, const Matrix& Y) {
    if (X.size() != Y.size()) {
        return false;
    }

    int n = static_cast<int>(X.size());
    for (int i = 0; i < n; i++) {
        if (X[i].size() != Y[i].size()) {
            return false;
        }
        for (int j = 0; j < static_cast<int>(X[i].size()); j++) {
            if (X[i][j] != Y[i][j]) {
                return false;
            }
        }
    }

    return true;
}

// Pure Strassen for powers of two
// Recursive Strassen multiplication for n = 2^k.
// Uses the professor's letter mapping and seven-product formulas.
Matrix strassenMultiply(const Matrix& A, const Matrix& B,
                        long long& multiplications,
                        long long& additionsSubtractions) {
    int n = static_cast<int>(A.size());

    if (n == 1) {
        Matrix C(1, std::vector<long long>(1));
        C[0][0] = A[0][0] * B[0][0];
        multiplications++;
        return C;
    }

    int mid = n / 2;

    // A blocks: a = A11, b = A12, c = A21, d = A22
    Matrix a = getBlock(A, 0, 0, mid);
    Matrix b = getBlock(A, 0, mid, mid);
    Matrix c = getBlock(A, mid, 0, mid);
    Matrix d = getBlock(A, mid, mid, mid);

    // B blocks: e = B11, g = B12, f = B21, h = B22
    Matrix e = getBlock(B, 0, 0, mid);
    Matrix g = getBlock(B, 0, mid, mid);
    Matrix f = getBlock(B, mid, 0, mid);
    Matrix h = getBlock(B, mid, mid, mid);

    // p1 = a * (g - h)
    Matrix gMinusH = subtractMatrix(g, h, additionsSubtractions);
    Matrix p1 = strassenMultiply(a, gMinusH, multiplications, additionsSubtractions);

    // p2 = (a + b) * h
    Matrix aPlusB = addMatrix(a, b, additionsSubtractions);
    Matrix p2 = strassenMultiply(aPlusB, h, multiplications, additionsSubtractions);

    // p3 = (c + d) * e
    Matrix cPlusD = addMatrix(c, d, additionsSubtractions);
    Matrix p3 = strassenMultiply(cPlusD, e, multiplications, additionsSubtractions);

    // p4 = d * (f - e)
    Matrix fMinusE = subtractMatrix(f, e, additionsSubtractions);
    Matrix p4 = strassenMultiply(d, fMinusE, multiplications, additionsSubtractions);

    // p5 = (a + d) * (e + h)
    Matrix aPlusD = addMatrix(a, d, additionsSubtractions);
    Matrix ePlusH = addMatrix(e, h, additionsSubtractions);
    Matrix p5 = strassenMultiply(aPlusD, ePlusH, multiplications, additionsSubtractions);

    // p6 = (b - d) * (f + h)
    Matrix bMinusD = subtractMatrix(b, d, additionsSubtractions);
    Matrix fPlusH = addMatrix(f, h, additionsSubtractions);
    Matrix p6 = strassenMultiply(bMinusD, fPlusH, multiplications, additionsSubtractions);

    // p7 = (a - c) * (e + g)
    Matrix aMinusC = subtractMatrix(a, c, additionsSubtractions);
    Matrix ePlusG = addMatrix(e, g, additionsSubtractions);
    Matrix p7 = strassenMultiply(aMinusC, ePlusG, multiplications, additionsSubtractions);

    // C11 = p5 + p4 - p2 + p6
    Matrix C11 = addMatrix(p5, p4, additionsSubtractions);
    C11 = subtractMatrix(C11, p2, additionsSubtractions);
    C11 = addMatrix(C11, p6, additionsSubtractions);

    // C12 = p1 + p2
    Matrix C12 = addMatrix(p1, p2, additionsSubtractions);

    // C21 = p3 + p4
    Matrix C21 = addMatrix(p3, p4, additionsSubtractions);

    // C22 = p5 + p1 - p3 - p7
    Matrix C22 = addMatrix(p5, p1, additionsSubtractions);
    C22 = subtractMatrix(C22, p3, additionsSubtractions);
    C22 = subtractMatrix(C22, p7, additionsSubtractions);

    Matrix C(n, std::vector<long long>(n));
    setBlock(C, C11, 0, 0);
    setBlock(C, C12, 0, mid);
    setBlock(C, C21, mid, 0);
    setBlock(C, C22, mid, mid);

    return C;
}

// Counter-free versions for wall-clock timing
// Runtime versions follow the same steps, with only counter updates removed.
Matrix directMultiplyRuntime(const Matrix& A, const Matrix& B) {
    int n = static_cast<int>(A.size());
    Matrix C(n, std::vector<long long>(n));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            C[i][j] = A[i][0] * B[0][j];
            for (int k = 1; k < n; k++) {
                C[i][j] = C[i][j] + A[i][k] * B[k][j];
            }
        }
    }
    return C;
}

Matrix addMatrixRuntime(const Matrix& X, const Matrix& Y) {
    int n = static_cast<int>(X.size());
    Matrix result(n, std::vector<long long>(n));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            result[i][j] = X[i][j] + Y[i][j];
        }
    }
    return result;
}

Matrix subtractMatrixRuntime(const Matrix& X, const Matrix& Y) {
    int n = static_cast<int>(X.size());
    Matrix result(n, std::vector<long long>(n));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            result[i][j] = X[i][j] - Y[i][j];
        }
    }
    return result;
}

Matrix strassenMultiplyRuntime(const Matrix& A, const Matrix& B) {
    int n = static_cast<int>(A.size());
    if (n == 1) {
        Matrix C(1, std::vector<long long>(1));
        C[0][0] = A[0][0] * B[0][0];
        return C;
    }

    int mid = n / 2;
    Matrix a = getBlock(A, 0, 0, mid);
    Matrix b = getBlock(A, 0, mid, mid);
    Matrix c = getBlock(A, mid, 0, mid);
    Matrix d = getBlock(A, mid, mid, mid);
    Matrix e = getBlock(B, 0, 0, mid);
    Matrix g = getBlock(B, 0, mid, mid);
    Matrix f = getBlock(B, mid, 0, mid);
    Matrix h = getBlock(B, mid, mid, mid);

    // p1 = a * (g - h)
    Matrix gMinusH = subtractMatrixRuntime(g, h);
    Matrix p1 = strassenMultiplyRuntime(a, gMinusH);
    // p2 = (a + b) * h
    Matrix aPlusB = addMatrixRuntime(a, b);
    Matrix p2 = strassenMultiplyRuntime(aPlusB, h);
    // p3 = (c + d) * e
    Matrix cPlusD = addMatrixRuntime(c, d);
    Matrix p3 = strassenMultiplyRuntime(cPlusD, e);
    // p4 = d * (f - e)
    Matrix fMinusE = subtractMatrixRuntime(f, e);
    Matrix p4 = strassenMultiplyRuntime(d, fMinusE);
    // p5 = (a + d) * (e + h)
    Matrix aPlusD = addMatrixRuntime(a, d);
    Matrix ePlusH = addMatrixRuntime(e, h);
    Matrix p5 = strassenMultiplyRuntime(aPlusD, ePlusH);
    // p6 = (b - d) * (f + h)
    Matrix bMinusD = subtractMatrixRuntime(b, d);
    Matrix fPlusH = addMatrixRuntime(f, h);
    Matrix p6 = strassenMultiplyRuntime(bMinusD, fPlusH);
    // p7 = (a - c) * (e + g)
    Matrix aMinusC = subtractMatrixRuntime(a, c);
    Matrix ePlusG = addMatrixRuntime(e, g);
    Matrix p7 = strassenMultiplyRuntime(aMinusC, ePlusG);

    // C11 = p5 + p4 - p2 + p6
    Matrix C11 = addMatrixRuntime(p5, p4);
    C11 = subtractMatrixRuntime(C11, p2);
    C11 = addMatrixRuntime(C11, p6);
    // C12 = p1 + p2
    Matrix C12 = addMatrixRuntime(p1, p2);
    // C21 = p3 + p4
    Matrix C21 = addMatrixRuntime(p3, p4);
    // C22 = p5 + p1 - p3 - p7
    Matrix C22 = addMatrixRuntime(p5, p1);
    C22 = subtractMatrixRuntime(C22, p3);
    C22 = subtractMatrixRuntime(C22, p7);

    Matrix C(n, std::vector<long long>(n));
    setBlock(C, C11, 0, 0);
    setBlock(C, C12, 0, mid);
    setBlock(C, C21, mid, 0);
    setBlock(C, C22, mid, mid);
    return C;
}

// Extension I: Hybrid Strassen
// Hybrid uses the same Strassen step, stopping at a Direct multiplication.
Matrix hybridMultiply(const Matrix& A, const Matrix& B,
                        long long& multiplications,
                        long long& additionsSubtractions, int cutoffN) {
    int n = static_cast<int>(A.size());

    if (n <= cutoffN) {
        return directMultiply(A, B, multiplications, additionsSubtractions);
    }

    int mid = n / 2;

    // A blocks: a = A11, b = A12, c = A21, d = A22
    Matrix a = getBlock(A, 0, 0, mid);
    Matrix b = getBlock(A, 0, mid, mid);
    Matrix c = getBlock(A, mid, 0, mid);
    Matrix d = getBlock(A, mid, mid, mid);

    // B blocks: e = B11, g = B12, f = B21, h = B22
    Matrix e = getBlock(B, 0, 0, mid);
    Matrix g = getBlock(B, 0, mid, mid);
    Matrix f = getBlock(B, mid, 0, mid);
    Matrix h = getBlock(B, mid, mid, mid);

    // p1 = a * (g - h)
    Matrix gMinusH = subtractMatrix(g, h, additionsSubtractions);
    Matrix p1 = hybridMultiply(a, gMinusH, multiplications, additionsSubtractions, cutoffN);

    // p2 = (a + b) * h
    Matrix aPlusB = addMatrix(a, b, additionsSubtractions);
    Matrix p2 = hybridMultiply(aPlusB, h, multiplications, additionsSubtractions, cutoffN);

    // p3 = (c + d) * e
    Matrix cPlusD = addMatrix(c, d, additionsSubtractions);
    Matrix p3 = hybridMultiply(cPlusD, e, multiplications, additionsSubtractions, cutoffN);

    // p4 = d * (f - e)
    Matrix fMinusE = subtractMatrix(f, e, additionsSubtractions);
    Matrix p4 = hybridMultiply(d, fMinusE, multiplications, additionsSubtractions, cutoffN);

    // p5 = (a + d) * (e + h)
    Matrix aPlusD = addMatrix(a, d, additionsSubtractions);
    Matrix ePlusH = addMatrix(e, h, additionsSubtractions);
    Matrix p5 = hybridMultiply(aPlusD, ePlusH, multiplications, additionsSubtractions, cutoffN);

    // p6 = (b - d) * (f + h)
    Matrix bMinusD = subtractMatrix(b, d, additionsSubtractions);
    Matrix fPlusH = addMatrix(f, h, additionsSubtractions);
    Matrix p6 = hybridMultiply(bMinusD, fPlusH, multiplications, additionsSubtractions, cutoffN);

    // p7 = (a - c) * (e + g)
    Matrix aMinusC = subtractMatrix(a, c, additionsSubtractions);
    Matrix ePlusG = addMatrix(e, g, additionsSubtractions);
    Matrix p7 = hybridMultiply(aMinusC, ePlusG, multiplications, additionsSubtractions, cutoffN);

    // C11 = p5 + p4 - p2 + p6
    Matrix C11 = addMatrix(p5, p4, additionsSubtractions);
    C11 = subtractMatrix(C11, p2, additionsSubtractions);
    C11 = addMatrix(C11, p6, additionsSubtractions);

    // C12 = p1 + p2
    Matrix C12 = addMatrix(p1, p2, additionsSubtractions);

    // C21 = p3 + p4
    Matrix C21 = addMatrix(p3, p4, additionsSubtractions);

    // C22 = p5 + p1 - p3 - p7
    Matrix C22 = addMatrix(p5, p1, additionsSubtractions);
    C22 = subtractMatrix(C22, p3, additionsSubtractions);
    C22 = subtractMatrix(C22, p7, additionsSubtractions);

    Matrix C(n, std::vector<long long>(n));
    setBlock(C, C11, 0, 0);
    setBlock(C, C12, 0, mid);
    setBlock(C, C21, mid, 0);
    setBlock(C, C22, mid, mid);

    return C;
}

Matrix hybridMultiplyRuntime(const Matrix& A, const Matrix& B, int cutoffN) {
    int n = static_cast<int>(A.size());
    if (n <= cutoffN) {
        return directMultiplyRuntime(A, B);
    }

    int mid = n / 2;
    Matrix a = getBlock(A, 0, 0, mid);
    Matrix b = getBlock(A, 0, mid, mid);
    Matrix c = getBlock(A, mid, 0, mid);
    Matrix d = getBlock(A, mid, mid, mid);
    Matrix e = getBlock(B, 0, 0, mid);
    Matrix g = getBlock(B, 0, mid, mid);
    Matrix f = getBlock(B, mid, 0, mid);
    Matrix h = getBlock(B, mid, mid, mid);

    // p1 = a * (g - h)
    Matrix gMinusH = subtractMatrixRuntime(g, h);
    Matrix p1 = hybridMultiplyRuntime(a, gMinusH, cutoffN);
    // p2 = (a + b) * h
    Matrix aPlusB = addMatrixRuntime(a, b);
    Matrix p2 = hybridMultiplyRuntime(aPlusB, h, cutoffN);
    // p3 = (c + d) * e
    Matrix cPlusD = addMatrixRuntime(c, d);
    Matrix p3 = hybridMultiplyRuntime(cPlusD, e, cutoffN);
    // p4 = d * (f - e)
    Matrix fMinusE = subtractMatrixRuntime(f, e);
    Matrix p4 = hybridMultiplyRuntime(d, fMinusE, cutoffN);
    // p5 = (a + d) * (e + h)
    Matrix aPlusD = addMatrixRuntime(a, d);
    Matrix ePlusH = addMatrixRuntime(e, h);
    Matrix p5 = hybridMultiplyRuntime(aPlusD, ePlusH, cutoffN);
    // p6 = (b - d) * (f + h)
    Matrix bMinusD = subtractMatrixRuntime(b, d);
    Matrix fPlusH = addMatrixRuntime(f, h);
    Matrix p6 = hybridMultiplyRuntime(bMinusD, fPlusH, cutoffN);
    // p7 = (a - c) * (e + g)
    Matrix aMinusC = subtractMatrixRuntime(a, c);
    Matrix ePlusG = addMatrixRuntime(e, g);
    Matrix p7 = hybridMultiplyRuntime(aMinusC, ePlusG, cutoffN);

    // C11 = p5 + p4 - p2 + p6
    Matrix C11 = addMatrixRuntime(p5, p4);
    C11 = subtractMatrixRuntime(C11, p2);
    C11 = addMatrixRuntime(C11, p6);
    // C12 = p1 + p2
    Matrix C12 = addMatrixRuntime(p1, p2);
    // C21 = p3 + p4
    Matrix C21 = addMatrixRuntime(p3, p4);
    // C22 = p5 + p1 - p3 - p7
    Matrix C22 = addMatrixRuntime(p5, p1);
    C22 = subtractMatrixRuntime(C22, p3);
    C22 = subtractMatrixRuntime(C22, p7);

    Matrix C(n, std::vector<long long>(n));
    setBlock(C, C11, 0, 0);
    setBlock(C, C12, 0, mid);
    setBlock(C, C21, mid, 0);
    setBlock(C, C22, mid, mid);
    return C;
}

// Extension II: padding and arbitrary-size Strassen
int nextPowerOfTwo(int n) {
    int size = 1;
    while (size < n) size *= 2;
    return size;
}

Matrix padMatrix(const Matrix& M, int size) {
    int n = static_cast<int>(M.size());
    Matrix padded(size, std::vector<long long>(size, 0));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) padded[i][j] = M[i][j];
    }
    return padded;
}

Matrix cropMatrix(const Matrix& M, int size) {
    Matrix cropped(size, std::vector<long long>(size));
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) cropped[i][j] = M[i][j];
    }
    return cropped;
}

Matrix strassenWholePadding(const Matrix& A, const Matrix& B,
                            long long& multiplications, long long& additionsSubtractions) {
    int n = static_cast<int>(A.size());
    int size = nextPowerOfTwo(n);
    Matrix result = strassenMultiply(padMatrix(A, size), padMatrix(B, size),
                                     multiplications, additionsSubtractions);
    return cropMatrix(result, n);
}

Matrix strassenWholePaddingRuntime(const Matrix& A, const Matrix& B) {
    int n = static_cast<int>(A.size());
    int size = nextPowerOfTwo(n);
    Matrix result = strassenMultiplyRuntime(padMatrix(A, size), padMatrix(B, size));
    return cropMatrix(result, n);
}

Matrix strassenOddPadding(const Matrix& A, const Matrix& B,
                        long long& multiplications,
                        long long& additionsSubtractions) {
    int n = static_cast<int>(A.size());

    if (n == 1) {
        Matrix C(1, std::vector<long long>(1));
        C[0][0] = A[0][0] * B[0][0];
        multiplications++;
        return C;
    }

    if (n % 2 != 0) {
        Matrix paddedA = padMatrix(A, n + 1);
        Matrix paddedB = padMatrix(B, n + 1);
        Matrix paddedC = strassenOddPadding(paddedA, paddedB,
                                            multiplications, additionsSubtractions);
        return cropMatrix(paddedC, n);
    }

    int mid = n / 2;

    // A blocks: a = A11, b = A12, c = A21, d = A22
    Matrix a = getBlock(A, 0, 0, mid);
    Matrix b = getBlock(A, 0, mid, mid);
    Matrix c = getBlock(A, mid, 0, mid);
    Matrix d = getBlock(A, mid, mid, mid);

    // B blocks: e = B11, g = B12, f = B21, h = B22
    Matrix e = getBlock(B, 0, 0, mid);
    Matrix g = getBlock(B, 0, mid, mid);
    Matrix f = getBlock(B, mid, 0, mid);
    Matrix h = getBlock(B, mid, mid, mid);

    // p1 = a * (g - h)
    Matrix gMinusH = subtractMatrix(g, h, additionsSubtractions);
    Matrix p1 = strassenOddPadding(a, gMinusH, multiplications, additionsSubtractions);

    // p2 = (a + b) * h
    Matrix aPlusB = addMatrix(a, b, additionsSubtractions);
    Matrix p2 = strassenOddPadding(aPlusB, h, multiplications, additionsSubtractions);

    // p3 = (c + d) * e
    Matrix cPlusD = addMatrix(c, d, additionsSubtractions);
    Matrix p3 = strassenOddPadding(cPlusD, e, multiplications, additionsSubtractions);

    // p4 = d * (f - e)
    Matrix fMinusE = subtractMatrix(f, e, additionsSubtractions);
    Matrix p4 = strassenOddPadding(d, fMinusE, multiplications, additionsSubtractions);

    // p5 = (a + d) * (e + h)
    Matrix aPlusD = addMatrix(a, d, additionsSubtractions);
    Matrix ePlusH = addMatrix(e, h, additionsSubtractions);
    Matrix p5 = strassenOddPadding(aPlusD, ePlusH, multiplications, additionsSubtractions);

    // p6 = (b - d) * (f + h)
    Matrix bMinusD = subtractMatrix(b, d, additionsSubtractions);
    Matrix fPlusH = addMatrix(f, h, additionsSubtractions);
    Matrix p6 = strassenOddPadding(bMinusD, fPlusH, multiplications, additionsSubtractions);

    // p7 = (a - c) * (e + g)
    Matrix aMinusC = subtractMatrix(a, c, additionsSubtractions);
    Matrix ePlusG = addMatrix(e, g, additionsSubtractions);
    Matrix p7 = strassenOddPadding(aMinusC, ePlusG, multiplications, additionsSubtractions);

    // C11 = p5 + p4 - p2 + p6
    Matrix C11 = addMatrix(p5, p4, additionsSubtractions);
    C11 = subtractMatrix(C11, p2, additionsSubtractions);
    C11 = addMatrix(C11, p6, additionsSubtractions);

    // C12 = p1 + p2
    Matrix C12 = addMatrix(p1, p2, additionsSubtractions);

    // C21 = p3 + p4
    Matrix C21 = addMatrix(p3, p4, additionsSubtractions);

    // C22 = p5 + p1 - p3 - p7
    Matrix C22 = addMatrix(p5, p1, additionsSubtractions);
    C22 = subtractMatrix(C22, p3, additionsSubtractions);
    C22 = subtractMatrix(C22, p7, additionsSubtractions);

    Matrix C(n, std::vector<long long>(n));
    setBlock(C, C11, 0, 0);
    setBlock(C, C12, 0, mid);
    setBlock(C, C21, mid, 0);
    setBlock(C, C22, mid, mid);

    return C;
}

Matrix strassenOddPaddingRuntime(const Matrix& A, const Matrix& B) {
    int n = static_cast<int>(A.size());
    if (n == 1) {
        Matrix C(1, std::vector<long long>(1));
        C[0][0] = A[0][0] * B[0][0];
        return C;
    }

    if (n % 2 != 0) {
        Matrix paddedA = padMatrix(A, n + 1);
        Matrix paddedB = padMatrix(B, n + 1);
        Matrix paddedC = strassenOddPaddingRuntime(paddedA, paddedB);
        return cropMatrix(paddedC, n);
    }

    int mid = n / 2;
    Matrix a = getBlock(A, 0, 0, mid);
    Matrix b = getBlock(A, 0, mid, mid);
    Matrix c = getBlock(A, mid, 0, mid);
    Matrix d = getBlock(A, mid, mid, mid);
    Matrix e = getBlock(B, 0, 0, mid);
    Matrix g = getBlock(B, 0, mid, mid);
    Matrix f = getBlock(B, mid, 0, mid);
    Matrix h = getBlock(B, mid, mid, mid);

    // p1 = a * (g - h)
    Matrix gMinusH = subtractMatrixRuntime(g, h);
    Matrix p1 = strassenOddPaddingRuntime(a, gMinusH);
    // p2 = (a + b) * h
    Matrix aPlusB = addMatrixRuntime(a, b);
    Matrix p2 = strassenOddPaddingRuntime(aPlusB, h);
    // p3 = (c + d) * e
    Matrix cPlusD = addMatrixRuntime(c, d);
    Matrix p3 = strassenOddPaddingRuntime(cPlusD, e);
    // p4 = d * (f - e)
    Matrix fMinusE = subtractMatrixRuntime(f, e);
    Matrix p4 = strassenOddPaddingRuntime(d, fMinusE);
    // p5 = (a + d) * (e + h)
    Matrix aPlusD = addMatrixRuntime(a, d);
    Matrix ePlusH = addMatrixRuntime(e, h);
    Matrix p5 = strassenOddPaddingRuntime(aPlusD, ePlusH);
    // p6 = (b - d) * (f + h)
    Matrix bMinusD = subtractMatrixRuntime(b, d);
    Matrix fPlusH = addMatrixRuntime(f, h);
    Matrix p6 = strassenOddPaddingRuntime(bMinusD, fPlusH);
    // p7 = (a - c) * (e + g)
    Matrix aMinusC = subtractMatrixRuntime(a, c);
    Matrix ePlusG = addMatrixRuntime(e, g);
    Matrix p7 = strassenOddPaddingRuntime(aMinusC, ePlusG);

    // C11 = p5 + p4 - p2 + p6
    Matrix C11 = addMatrixRuntime(p5, p4);
    C11 = subtractMatrixRuntime(C11, p2);
    C11 = addMatrixRuntime(C11, p6);
    // C12 = p1 + p2
    Matrix C12 = addMatrixRuntime(p1, p2);
    // C21 = p3 + p4
    Matrix C21 = addMatrixRuntime(p3, p4);
    // C22 = p5 + p1 - p3 - p7
    Matrix C22 = addMatrixRuntime(p5, p1);
    C22 = subtractMatrixRuntime(C22, p3);
    C22 = subtractMatrixRuntime(C22, p7);

    Matrix C(n, std::vector<long long>(n));
    setBlock(C, C11, 0, 0);
    setBlock(C, C12, 0, mid);
    setBlock(C, C21, mid, 0);
    setBlock(C, C22, mid, mid);
    return C;
}

// Input and output for power-of-two matrices
void readInteractive(int& n, Matrix& A, Matrix& B) {
    while (true) {
        std::cout << "Enter matrix size n: ";
        std::cin >> n;
        if (isPowerOfTwo(n)) {
            break;
        }
        std::cout << "n must be a positive power of 2.\n";
        std::cout << "Examples: 1, 2, 4, 8, 16, 32, ...\n";
    }

    A.assign(n, std::vector<long long>(n));
    B.assign(n, std::vector<long long>(n));

    std::cout << "\nEnter matrix A (" << n << " rows):\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            std::cin >> A[i][j];
        }
    }

    std::cout << "\nEnter matrix B (" << n << " rows):\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            std::cin >> B[i][j];
        }
    }
}

bool readFromFile(const std::string& filename, int& n, Matrix& A, Matrix& B) {
    std::ifstream inFile(filename);
    if (!inFile) {
        std::cout << "Could not open file: " << filename << '\n';
        return false;
    }

    inFile >> n;
    if (!isPowerOfTwo(n)) {
        std::cout << "n must be a positive power of 2.\n";
        std::cout << "Examples: 1, 2, 4, 8, 16, 32, ...\n";
        return false;
    }

    A.assign(n, std::vector<long long>(n));
    B.assign(n, std::vector<long long>(n));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            inFile >> A[i][j];
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            inFile >> B[i][j];
        }
    }

    return true;
}

bool writeMatrixToFile(const Matrix& C, const std::string& filename) {
    std::ofstream outFile(filename);
    if (!outFile) {
        std::cout << "Could not write file: " << filename << '\n';
        return false;
    }

    int n = static_cast<int>(C.size());
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            outFile << C[i][j];
            if (j + 1 < n) {
                outFile << ' ';
            }
        }
        outFile << '\n';
    }

    return true;
}

void processOneInput(int n, const Matrix& A, const Matrix& B) {
    long long directMult = 0;
    long long directAdd = 0;
    long long strassenMult = 0;
    long long strassenAddSub = 0;

    Matrix directC = directMultiply(A, B, directMult, directAdd);
    Matrix strassenC = strassenMultiply(A, B, strassenMult, strassenAddSub);

    bool match = matricesEqual(directC, strassenC);
    std::cout << "\nDirect and Strassen results match: "
              << (match ? "PASS" : "FAIL") << '\n';

    if (n <= DISPLAY_LIMIT) {
        std::cout << "\nA =\n";
        printMatrix(A);
        std::cout << "\nB =\n";
        printMatrix(B);
        std::cout << "\nC = A * B =\n";
        printMatrix(directC);
    } else {
        std::string filename;
        std::cout << "n is larger than " << DISPLAY_LIMIT
                  << ", so the full matrices are not printed.\n";
        std::cout << "Enter output file name: ";
        std::cin >> filename;
        if (writeMatrixToFile(directC, filename)) {
            std::cout << "Product written to " << filename << '\n';
        }
    }

    std::cout << "\nDirect:\n";
    std::cout << "  multiplications = " << directMult << '\n';
    std::cout << "  additions = " << directAdd << '\n';
    std::cout << "\nStrassen:\n";
    std::cout << "  multiplications = " << strassenMult << '\n';
    std::cout << "  additions/subtractions = " << strassenAddSub << '\n';
}

// Performance Evaluation I: arithmetic operation counts
// Stores one measured row; the existing algorithms still use their own counters.
struct OperationCountRow {
    int n;
    long long additionsSubtractions;
    long long multiplications;
    bool theoryMatches;
};

void printOperationTable(const std::vector<OperationCountRow>& rows,
                         const std::string& title) {
    std::cout << '\n' << title << '\n';
    std::cout << std::setw(10) << "n" << std::setw(22) << "add/sub"
              << std::setw(22) << "multiplications" << std::setw(22) << "total"
              << "  theory check\n";
    std::cout << std::string(90, '-') << '\n';
    for (const OperationCountRow& row : rows) {
        std::cout << std::setw(10) << row.n
                  << std::setw(22) << row.additionsSubtractions
                  << std::setw(22) << row.multiplications
                  << std::setw(22) << row.additionsSubtractions + row.multiplications
                  << "  " << (row.theoryMatches ? "PASS" : "FAIL") << '\n';
    }
}

bool writeOperationCsv(const std::vector<OperationCountRow>& rows,
                       const std::string& filename) {
    std::ofstream out(filename);
    if (!out) {
        std::cout << "Could not open CSV: " << filename << '\n';
        return false;
    }
    out << "n,additions_subtractions,multiplications,total\n";
    for (const OperationCountRow& row : rows) {
        out << row.n << ',' << row.additionsSubtractions << ','
            << row.multiplications << ','
            << row.additionsSubtractions + row.multiplications << '\n';
    }
    out.close();
    if (!out) {
        std::cout << "Could not finish writing CSV: " << filename << '\n';
        return false;
    }
    return true;
}

void runOperationCountExperiment() {
    int maxN = 0;
    while (true) {
        std::cout << "Enter largest n for operation-count experiment\n"
                  << "(power of 2, e.g. 16, 32, 64, 128, 256): ";
        if (!(std::cin >> maxN)) {
            if (std::cin.eof()) {
                return;
            }
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Please enter an integer.\n";
            continue;
        }
        if (!isPowerOfTwo(maxN)) {
            std::cout << "n must be a positive power of 2.\n";
            continue;
        }
        // Direct total = n^2(2n - 1). Check before multiplying to avoid overflow.
        long long nSquared = static_cast<long long>(maxN) * maxN;
        if (nSquared > std::numeric_limits<long long>::max() / (2LL * maxN - 1)) {
            std::cout << "That n would overflow the operation counters. Choose a smaller n.\n";
            continue;
        }
        break;
    }

    std::vector<OperationCountRow> directRows;
    std::vector<OperationCountRow> strassenRows;
    // Strassen base case. Each doubling below applies the integer recurrences.
    long long expectedStrassenMult = 1;
    long long expectedStrassenAddSub = 0;

    for (int n = 1; n <= maxN; n *= 2) {
        std::cout << "Running n = " << n << "..." << std::endl;
        Matrix A(n, std::vector<long long>(n, 1));
        Matrix B(n, std::vector<long long>(n, 1));
        long long directMult = 0;
        long long directAdd = 0;
        long long strassenMult = 0;
        long long strassenAddSub = 0;
        Matrix directC = directMultiply(A, B, directMult, directAdd);
        Matrix strassenC = strassenMultiply(A, B, strassenMult, strassenAddSub);

        long long expectedDirectMult = static_cast<long long>(n) * n * n;
        long long expectedDirectAdd = static_cast<long long>(n) * n * (n - 1);
        if (n > 1) {
            long long half = n / 2;
            expectedStrassenMult = 7 * expectedStrassenMult;
            expectedStrassenAddSub = 7 * expectedStrassenAddSub + 18 * half * half;
        }
        // Matching both components also verifies their sum (the total).
        bool directOk = directMult == expectedDirectMult && directAdd == expectedDirectAdd;
        bool strassenOk = strassenMult == expectedStrassenMult &&
                          strassenAddSub == expectedStrassenAddSub;
        directRows.push_back({n, directAdd, directMult, directOk});
        strassenRows.push_back({n, strassenAddSub, strassenMult, strassenOk});

        bool productsOk = true;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (directC[i][j] != n || strassenC[i][j] != n) {
                    productsOk = false;
                }
            }
        }
        std::cout << "All-ones product check: " << (productsOk ? "PASS" : "FAIL") << '\n';
        if (!directOk || !strassenOk || !productsOk) {
            printOperationTable(directRows, "Direct multiplication operation counts");
            printOperationTable(strassenRows, "Strassen operation counts");
            std::cout << "Experiment stopped: investigate the failed check. CSV files were not updated.\n";
            return;
        }
    }

    printOperationTable(directRows, "Direct multiplication operation counts");
    printOperationTable(strassenRows, "Strassen operation counts");

    std::error_code error;
    std::filesystem::create_directories("results", error);
    if (error) {
        std::cout << "Could not create results directory: " << error.message() << '\n';
        return;
    }
    if (!writeOperationCsv(directRows, "results/direct_operation_counts.csv")) {
        return;
    }
    if (!writeOperationCsv(strassenRows, "results/strassen_operation_counts.csv")) {
        return;
    }

    // Adjacent Direct/Strassen columns make spreadsheet comparisons convenient.
    std::ofstream combined("results/operation_counts_combined.csv");
    combined << "n,direct_add_sub,direct_mult,direct_total,"
             << "strassen_add_sub,strassen_mult,strassen_total\n";
    for (std::size_t i = 0; i < directRows.size(); i++) {
        const OperationCountRow& d = directRows[i];
        const OperationCountRow& s = strassenRows[i];
        combined << d.n << ',' << d.additionsSubtractions << ',' << d.multiplications
                 << ',' << d.additionsSubtractions + d.multiplications
                 << ',' << s.additionsSubtractions << ',' << s.multiplications
                 << ',' << s.additionsSubtractions + s.multiplications << '\n';
    }
    combined.close();
    if (!combined) {
        std::cout << "Could not write results/operation_counts_combined.csv\n";
        return;
    }
    std::cout << "\nSaved measured counts to:\n"
              << "results/direct_operation_counts.csv\n"
              << "results/strassen_operation_counts.csv\n"
              << "results/operation_counts_combined.csv\n";
}

// Performance Evaluation II: wall-clock timing
const double RUNTIME_TARGET_SECONDS = 0.1;
const double RUNTIME_SLOW_BATCH_LIMIT = 1.0;
const int RUNTIME_MAX_REPETITIONS = 1000000;

struct RuntimeRow {
    int n;
    int repetitions;
    double directSeconds;
    double strassenSeconds;
};

bool runtimeProductIsCorrect(const Matrix& C, int n) {
    if (static_cast<int>(C.size()) != n) {
        return false;
    }
    for (const std::vector<long long>& row : C) {
        if (static_cast<int>(row.size()) != n) {
            return false;
        }
        for (long long value : row) {
            if (value != n) {
                return false;
            }
        }
    }
    return true;
}

// Returns total batch seconds, or -1 if the result check fails.
double measureRuntimeBatch(const Matrix& A, const Matrix& B,
                           int repetitions, bool useStrassen) {
    Matrix result;
    // One observable scalar write per repetition keeps each result in use.
    volatile long long resultSink = 0;
    auto start = std::chrono::steady_clock::now();
    for (int repetition = 0; repetition < repetitions; repetition++) {
        if (useStrassen) {
            result = strassenMultiplyRuntime(A, B);
        } else {
            result = directMultiplyRuntime(A, B);
        }
        resultSink = result[0][0];
    }
    auto end = std::chrono::steady_clock::now();

    // Full verification and destruction of the final result are outside timing.
    int n = static_cast<int>(A.size());
    if (resultSink != n || !runtimeProductIsCorrect(result, n)) {
        std::cout << "Runtime result check: FAIL\n";
        return -1.0;
    }
    return std::chrono::duration<double>(end - start).count();
}

// Calibration batches choose m; separate fresh batches provide reported times.
int chooseRuntimeRepetitions(const Matrix& A, const Matrix& B) {
    int repetitions = 1;
    while (true) {
        double directSeconds = measureRuntimeBatch(A, B, repetitions, false);
        if (directSeconds < 0) {
            return 0;
        }
        double strassenSeconds = measureRuntimeBatch(A, B, repetitions, true);
        if (strassenSeconds < 0) {
            return 0;
        }
        double fasterSeconds = std::min(directSeconds, strassenSeconds);
        double slowerSeconds = std::max(directSeconds, strassenSeconds);
        if (fasterSeconds >= RUNTIME_TARGET_SECONDS ||
            repetitions == RUNTIME_MAX_REPETITIONS) {
            return repetitions;
        }

        int next = std::min(2 * repetitions, RUNTIME_MAX_REPETITIONS);
        double growth = static_cast<double>(next) / repetitions;
        // A soft limit: do not grow a batch predicted to exceed one second.
        // A single multiplication can itself exceed this limit for large n.
        if (slowerSeconds * growth > RUNTIME_SLOW_BATCH_LIMIT) {
            return repetitions;
        }
        repetitions = next;
    }
}

bool writeRuntimeCsv(const std::vector<RuntimeRow>& rows) {
    std::error_code error;
    std::filesystem::create_directories("results", error);
    if (error) {
        std::cout << "Could not create results directory: " << error.message() << '\n';
        return false;
    }
    std::ofstream out("results/runtime_comparison.csv");
    if (!out) {
        std::cout << "Could not open results/runtime_comparison.csv\n";
        return false;
    }
    out << "n,repetitions,direct_seconds,strassen_seconds\n";
    out << std::scientific << std::setprecision(12);
    for (const RuntimeRow& row : rows) {
        out << row.n << ',' << row.repetitions << ','
            << row.directSeconds << ',' << row.strassenSeconds << '\n';
    }
    out.close();
    if (!out) {
        std::cout << "Could not finish writing results/runtime_comparison.csv\n";
        return false;
    }
    return true;
}

void runRuntimeExperiment() {
    int maxN = 0;
    while (true) {
        std::cout << "Enter largest n for runtime experiment\n"
                  << "(power of 2, e.g. 64, 128, 256): ";
        if (!(std::cin >> maxN)) {
            if (std::cin.eof()) {
                return;
            }
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Please enter an integer.\n";
            continue;
        }
        if (!isPowerOfTwo(maxN)) {
            std::cout << "n must be a positive power of 2.\n";
            continue;
        }
        break;
    }

    std::cout << "Target: faster batch >= 0.1 s, up to 1000000 repetitions.\n"
              << "Calibration stops growing batches predicted to exceed 1 s for either method.\n";
    std::vector<RuntimeRow> rows;
    for (int n = 1; ; n *= 2) {
        std::cout << "Checking and timing n = " << n << "..." << std::endl;
        Matrix A(n, std::vector<long long>(n, 1));
        Matrix B(n, std::vector<long long>(n, 1));
        {
            long long directMult = 0;
            long long directAdd = 0;
            long long strassenMult = 0;
            long long strassenAdd = 0;
            Matrix countedDirect = directMultiply(A, B, directMult, directAdd);
            Matrix countedStrassen = strassenMultiply(A, B, strassenMult, strassenAdd);
            // One untimed warm-up per runtime algorithm, also used for verification.
            Matrix warmDirect = directMultiplyRuntime(A, B);
            Matrix warmStrassen = strassenMultiplyRuntime(A, B);
            bool correct = matricesEqual(warmDirect, countedDirect) &&
                           matricesEqual(warmStrassen, countedStrassen) &&
                           matricesEqual(warmDirect, warmStrassen) &&
                           runtimeProductIsCorrect(warmDirect, n) &&
                           runtimeProductIsCorrect(warmStrassen, n);
            std::cout << "Counted/runtime and all-ones checks: "
                      << (correct ? "PASS" : "FAIL") << '\n';
            if (!correct) {
                std::cout << "Experiment stopped. Runtime CSV was not updated.\n";
                return;
            }
        }

        int repetitions = chooseRuntimeRepetitions(A, B);
        if (repetitions == 0) {
            std::cout << "Experiment stopped. Runtime CSV was not updated.\n";
            return;
        }
        // Fresh final batches; calibration measurements are discarded.
        double directBatch = measureRuntimeBatch(A, B, repetitions, false);
        if (directBatch <= 0) {
            std::cout << "FAIL: invalid Direct timing. Runtime CSV was not updated.\n";
            return;
        }
        double strassenBatch = measureRuntimeBatch(A, B, repetitions, true);
        if (strassenBatch <= 0) {
            std::cout << "FAIL: invalid Strassen timing. Runtime CSV was not updated.\n";
            return;
        }
        rows.push_back({n, repetitions, directBatch / repetitions, strassenBatch / repetitions});
        if (std::min(directBatch, strassenBatch) < RUNTIME_TARGET_SECONDS) {
            std::cout << "Faster batch below 0.1 s target with bounded repetitions.\n";
        }
        if (n == maxN) {
            break;
        }
    }

    std::cout << "\nWall-clock performance\n";
    std::cout << std::setw(8) << "n" << std::setw(16) << "repetitions"
              << std::setw(22) << "Direct avg (s)" << std::setw(22) << "Strassen avg (s)"
              << "  faster\n" << std::string(80, '-') << '\n';
    auto previousFlags = std::cout.flags();
    auto previousPrecision = std::cout.precision();
    std::cout << std::scientific << std::setprecision(9);
    for (const RuntimeRow& row : rows) {
        std::string faster = "tie";
        if (row.directSeconds < row.strassenSeconds) {
            faster = "Direct";
        } else if (row.strassenSeconds < row.directSeconds) {
            faster = "Strassen";
        }
        std::cout << std::setw(8) << row.n << std::setw(16) << row.repetitions
                  << std::setw(22) << row.directSeconds << std::setw(22) << row.strassenSeconds
                  << "  " << faster << '\n';
    }
    std::cout.flags(previousFlags);
    std::cout.precision(previousPrecision);
    if (writeRuntimeCsv(rows)) {
        std::cout << "Average seconds per multiplication saved to results/runtime_comparison.csv\n";
    }
}

// Time one Hybrid batch using the same clock and result use as the other methods.
double measureHybridBatch(const Matrix& A, const Matrix& B, int repetitions, int cutoffN) {
    Matrix result;
    volatile long long resultSink = 0;
    auto start = std::chrono::steady_clock::now();
    for (int i = 0; i < repetitions; i++) {
        result = hybridMultiplyRuntime(A, B, cutoffN);
        resultSink = result[0][0];
    }
    auto end = std::chrono::steady_clock::now();
    if (resultSink != static_cast<int>(A.size()) ||
        !runtimeProductIsCorrect(result, static_cast<int>(A.size()))) {
        std::cout << "Hybrid result check: FAIL\n";
        return -1;
    }
    return std::chrono::duration<double>(end - start).count();
}

void runHybridExtension() {
    const int testN = 512;
    const int candidates[] = {2, 4, 8, 16, 32, 64, 128, 256};
    Matrix testA(testN, std::vector<long long>(testN, 1));
    Matrix testB(testN, std::vector<long long>(testN, 1));
    std::filesystem::create_directories("results");
    std::ofstream sweep("results/hybrid_cutoff_experiment.csv");
    if (!sweep) { std::cout << "Could not write cutoff CSV.\n"; return; }
    sweep << "cutoff_n,hybrid_seconds\n";
    int bestCutoff = 0;
    double bestSeconds = std::numeric_limits<double>::max();
    std::cout << "Hybrid cutoff sweep at n = " << testN << "\n";
    for (int cutoff : candidates) {
        Matrix warm = hybridMultiplyRuntime(testA, testB, cutoff);
        if (!runtimeProductIsCorrect(warm, testN)) { std::cout << "FAIL\n"; return; }
        double seconds = measureHybridBatch(testA, testB, 1, cutoff);
        if (seconds <= 0) { return; }
        sweep << cutoff << ',' << std::scientific << std::setprecision(12) << seconds << '\n';
        std::cout << "cutoff " << cutoff << ": " << seconds << " s\n";
        if (seconds < bestSeconds) { bestSeconds = seconds; bestCutoff = cutoff; }
    }
    sweep.close();
    std::cout << "Fastest tested cutoff: " << bestCutoff << "\n";

    // Read the existing measured tables; retain their Direct and Strassen columns.
    std::ifstream operations("results/operation_counts_combined.csv");
    std::ifstream times("results/runtime_comparison.csv");
    if (!operations || !times) { std::cout << "Existing comparison CSV missing.\n"; return; }
    std::string line;
    std::getline(operations, line);
    std::getline(times, line);
    struct ExistingOperation { int n; long long da, dm, dt, sa, sm, st; };
    struct ExistingTime { int n, repetitions; double direct, strassen; };
    std::vector<ExistingOperation> oldOperations;
    std::vector<ExistingTime> oldTimes;
    while (std::getline(operations, line)) {
        std::replace(line.begin(), line.end(), ',', ' ');
        std::istringstream row(line);
        ExistingOperation value;
        if (row >> value.n >> value.da >> value.dm >> value.dt >>
            value.sa >> value.sm >> value.st) oldOperations.push_back(value);
    }
    while (std::getline(times, line)) {
        std::replace(line.begin(), line.end(), ',', ' ');
        std::istringstream row(line);
        ExistingTime value;
        if (row >> value.n >> value.repetitions >> value.direct >> value.strassen)
            oldTimes.push_back(value);
    }
    if (oldOperations.empty() || oldTimes.empty()) { std::cout << "Empty comparison data.\n"; return; }
    std::ofstream operationOut("results/operation_counts_hybrid.csv");
    std::ofstream runtimeOut("results/runtime_hybrid.csv");
    operationOut << "n,direct_add_sub,direct_mult,direct_total,strassen_add_sub,strassen_mult,strassen_total,hybrid_add_sub,hybrid_mult,hybrid_total\n";
    runtimeOut << "n,repetitions,direct_seconds,strassen_seconds,hybrid_seconds\n";
    runtimeOut << std::scientific << std::setprecision(12);
    std::cout << "\nOperation counts: n | Direct add,mult,total | Strassen add,mult,total | Hybrid add,mult,total\n";
    for (const ExistingOperation& row : oldOperations) {
        Matrix A(row.n, std::vector<long long>(row.n, 1));
        Matrix B(row.n, std::vector<long long>(row.n, 1));
        long long mult = 0, add = 0;
        Matrix hybrid = hybridMultiply(A, B, mult, add, bestCutoff);
        long long directMult = 0, directAdd = 0, strassenMult = 0, strassenAdd = 0;
        Matrix direct = directMultiply(A, B, directMult, directAdd);
        Matrix strassen = strassenMultiply(A, B, strassenMult, strassenAdd);
        if (!matricesEqual(direct, strassen) || !matricesEqual(direct, hybrid) ||
            !runtimeProductIsCorrect(hybrid, row.n) ||
            directMult != row.dm || directAdd != row.da ||
            strassenMult != row.sm || strassenAdd != row.sa) {
            std::cout << "Three-way correctness/count check FAIL at n = " << row.n << '\n';
            return;
        }
        operationOut << row.n << ',' << row.da << ',' << row.dm << ',' << row.dt
                     << ',' << row.sa << ',' << row.sm << ',' << row.st << ','
                     << add << ',' << mult << ',' << add + mult << '\n';
        std::cout << row.n << " | " << row.da << ',' << row.dm << ',' << row.dt
                  << " | " << row.sa << ',' << row.sm << ',' << row.st
                  << " | " << add << ',' << mult << ',' << add + mult << '\n';
    }
    for (std::size_t i = 1; i < oldOperations.size(); i++) {
        if (oldOperations[i - 1].dt < oldOperations[i - 1].st &&
            oldOperations[i].st < oldOperations[i].dt) {
            std::cout << "Operation-count crossover lies between n = "
                      << oldOperations[i - 1].n << " and n = " << oldOperations[i].n << ".\n";
        }
    }
    std::cout << "\nRuntime: n | repetitions | Direct, Strassen, Hybrid average seconds\n";
    for (const ExistingTime& row : oldTimes) {
        Matrix A(row.n, std::vector<long long>(row.n, 1));
        Matrix B(row.n, std::vector<long long>(row.n, 1));
        Matrix warm = hybridMultiplyRuntime(A, B, bestCutoff);
        if (!runtimeProductIsCorrect(warm, row.n)) { std::cout << "FAIL\n"; return; }
        double seconds = measureHybridBatch(A, B, row.repetitions, bestCutoff);
        if (seconds <= 0) { return; }
        runtimeOut << row.n << ',' << row.repetitions << ',' << row.direct << ','
                   << row.strassen << ',' << seconds / row.repetitions << '\n';
        std::cout << row.n << " | " << row.repetitions << " | " << row.direct
                  << ", " << row.strassen << ", " << seconds / row.repetitions << '\n';
    }
    bool runtimeCrossover = false;
    for (const ExistingTime& row : oldTimes) {
        if (row.n > 1 && row.strassen < row.direct) runtimeCrossover = true;
    }
    if (!runtimeCrossover) {
        std::cout << "Pure Direct-vs-Strassen runtime crossover not observed through n = "
                  << oldTimes.back().n << ".\n";
    }
    std::cout << "Saved Hybrid comparison CSVs under results/.\n";
}

// Extension II: examples, experiments, and input
Matrix arbitraryExample(int n, bool first) {
    Matrix M(n, std::vector<long long>(n));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            M[i][j] = first ? i + j + 1 : (i == j ? 2 : 1);
        }
    }
    return M;
}

bool checkArbitrarySize(int n, bool display) {
    Matrix A = arbitraryExample(n, true);
    Matrix B = arbitraryExample(n, false);
    long long dm = 0, da = 0, wm = 0, wa = 0, om = 0, oa = 0;
    Matrix direct = directMultiply(A, B, dm, da);
    Matrix whole = strassenWholePadding(A, B, wm, wa);
    Matrix odd = strassenOddPadding(A, B, om, oa);
    bool ok = matricesEqual(direct, whole) && matricesEqual(direct, odd);
    std::cout << "n = " << n << ": " << (ok ? "PASS" : "FAIL")
              << ", whole padding size = " << nextPowerOfTwo(n) << '\n';
    if (ok && display) {
        std::cout << "A =\n"; printMatrix(A);
        std::cout << "B =\n"; printMatrix(B);
        std::cout << "C = A * B =\n"; printMatrix(direct);
    }
    return ok;
}

bool runArbitraryExamples() {
    for (int n : {3, 5, 7, 9, 6, 10, 12, 15, 17, 24, 31, 33}) {
        if (!checkArbitrarySize(n, n == 3 || n == 5 || n == 7 || n == 9)) return false;
    }
    return true;
}

Matrix arbitraryRuntimeMethod(const Matrix& A, const Matrix& B, int method) {
    if (method == 0) return directMultiplyRuntime(A, B);
    if (method == 1) return strassenWholePaddingRuntime(A, B);
    return strassenOddPaddingRuntime(A, B);
}

double measureArbitraryBatch(const Matrix& A, const Matrix& B, int method, int repetitions) {
    Matrix result;
    volatile long long sink = 0;
    auto start = std::chrono::steady_clock::now();
    for (int i = 0; i < repetitions; i++) {
        result = arbitraryRuntimeMethod(A, B, method);
        sink = result[0][0];
    }
    auto end = std::chrono::steady_clock::now();
    int n = static_cast<int>(A.size());
    if (sink != n || !runtimeProductIsCorrect(result, n)) return -1;
    return std::chrono::duration<double>(end - start).count();
}

void runArbitraryPerformance() {
    const std::string families[] = {"2^k+1", "2^(k+1)-1", "3*2^(k-1)"};
    const std::vector<std::vector<int>> sizes = {
        {3, 5, 9, 17, 33}, {3, 7, 15, 31}, {3, 6, 12, 24, 48}
    };
    const std::string methods[] = {"Direct", "Whole", "Odd"};
    std::filesystem::create_directories("results");
    std::ofstream counts("results/arbitrary_n_counts.csv");
    std::ofstream times("results/arbitrary_n_runtime.csv");
    if (!counts || !times) { std::cout << "Could not create Extension II CSV files.\n"; return; }
    counts << "family,n,method,add_sub,multiplications,total\n";
    times << "family,n,method,repetitions,seconds\n";
    times << std::scientific << std::setprecision(12);

    for (int family = 0; family < 3; family++) {
        for (int n : sizes[family]) {
            Matrix A(n, std::vector<long long>(n, 1));
            Matrix B(n, std::vector<long long>(n, 1));
            long long mult[3] = {0, 0, 0}, add[3] = {0, 0, 0};
            Matrix products[3] = {
                directMultiply(A, B, mult[0], add[0]),
                strassenWholePadding(A, B, mult[1], add[1]),
                strassenOddPadding(A, B, mult[2], add[2])
            };
            if (!matricesEqual(products[0], products[1]) ||
                !matricesEqual(products[0], products[2]) ||
                !runtimeProductIsCorrect(products[0], n)) {
                std::cout << "FAIL at n = " << n << ". Experiment stopped.\n";
                return;
            }
            for (int method = 0; method < 3; method++) {
                Matrix warm = arbitraryRuntimeMethod(A, B, method);
                if (!matricesEqual(warm, products[method])) {
                    std::cout << "Runtime version FAIL at n = " << n << '\n'; return;
                }
            }
            // Double one shared repetition count until the fastest batch is measurable.
            // Stop before the predicted slowest batch becomes too long.
            int repetitions = 1;
            while (true) {
                double batch[3];
                for (int method = 0; method < 3; method++)
                    batch[method] = measureArbitraryBatch(A, B, method, repetitions);
                if (batch[0] <= 0 || batch[1] <= 0 || batch[2] <= 0) {
                    std::cout << "Timing FAIL at n = " << n << '\n'; return;
                }
                double fastest = std::min(batch[0], std::min(batch[1], batch[2]));
                double slowest = std::max(batch[0], std::max(batch[1], batch[2]));
                if (fastest >= 0.01 || repetitions >= 100000 || slowest * 2 > 0.5)
                    break;
                repetitions *= 2;
            }
            // Calibration above is discarded; these fresh batches are reported.
            for (int method = 0; method < 3; method++) {
                double seconds = measureArbitraryBatch(A, B, method, repetitions);
                if (seconds <= 0) { std::cout << "Timing FAIL at n = " << n << '\n'; return; }
                counts << families[family] << ',' << n << ',' << methods[method] << ','
                       << add[method] << ',' << mult[method] << ','
                       << add[method] + mult[method] << '\n';
                times << families[family] << ',' << n << ',' << methods[method] << ','
                      << repetitions << ',' << seconds / repetitions << '\n';
            }
            std::cout << families[family] << " n = " << n << ": PASS, repetitions = "
                      << repetitions << ", whole padding size = " << nextPowerOfTwo(n) << '\n';
        }
    }
    std::cout << "Saved results/arbitrary_n_counts.csv and results/arbitrary_n_runtime.csv\n";
}

void readArbitraryInteractive(int& n, Matrix& A, Matrix& B) {
    do {
        std::cout << "Enter positive matrix size n: ";
        std::cin >> n;
    } while (n < 1);
    A.assign(n, std::vector<long long>(n));
    B.assign(n, std::vector<long long>(n));
    std::cout << "Enter matrix A (" << n << " rows):\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) std::cin >> A[i][j];
    std::cout << "Enter matrix B (" << n << " rows):\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) std::cin >> B[i][j];
}

bool readArbitraryFile(const std::string& filename, int& n, Matrix& A, Matrix& B) {
    std::ifstream file(filename);
    if (!file) { std::cout << "Could not open " << filename << '\n'; return false; }
    file >> n;
    if (n < 1) { std::cout << "n must be positive.\n"; return false; }
    A.assign(n, std::vector<long long>(n));
    B.assign(n, std::vector<long long>(n));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) file >> A[i][j];
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) file >> B[i][j];
    return true;
}

void processArbitraryInput(int n, const Matrix& A, const Matrix& B) {
    long long dm = 0, da = 0, wm = 0, wa = 0, om = 0, oa = 0;
    Matrix direct = directMultiply(A, B, dm, da);
    Matrix whole = strassenWholePadding(A, B, wm, wa);
    Matrix odd = strassenOddPadding(A, B, om, oa);
    bool match = matricesEqual(direct, whole) && matricesEqual(direct, odd);
    std::cout << "Direct, Whole, and Odd results match: " << (match ? "PASS" : "FAIL") << '\n';
    if (!match) return;
    if (n <= DISPLAY_LIMIT) {
        std::cout << "A =\n"; printMatrix(A);
        std::cout << "B =\n"; printMatrix(B);
        std::cout << "C = A * B =\n"; printMatrix(direct);
    } else {
        std::string filename;
        std::cout << "Enter output file name: ";
        std::cin >> filename;
        if (writeMatrixToFile(direct, filename)) std::cout << "Product written to " << filename << '\n';
    }
    std::cout << "Whole padding size = " << nextPowerOfTwo(n) << '\n';
}

void runArbitraryExtension() {
    std::cout << "1. Correctness examples\n2. Performance experiment\n3. Both\n"
              << "4. Enter arbitrary-size matrices\n5. Read arbitrary-size data file\nChoice: ";
    int choice = 0;
    std::cin >> choice;
    if (choice == 1 || choice == 3) {
        if (!runArbitraryExamples()) return;
    }
    if (choice == 2 || choice == 3) {
        // The same deterministic examples are checked before any measurement.
        if (choice == 2 && !runArbitraryExamples()) return;
        runArbitraryPerformance();
    }
    if (choice == 4 || choice == 5) {
        int n = 0;
        Matrix A, B;
        if (choice == 4) {
            readArbitraryInteractive(n, A, B);
        } else {
            std::string filename;
            std::cout << "Enter input file name: ";
            std::cin >> filename;
            if (!readArbitraryFile(filename, n, A, B)) return;
        }
        processArbitraryInput(n, A, B);
    }
}

// Tests and menu
void printMenu() {
    std::cout << "\nC Sc 70010 - Matrix Multiplication Project\n\n";
    std::cout << "Input method:\n";
    std::cout << "1. Interactive input\n";
    std::cout << "2. Read from data file\n";
    std::cout << "3. Performance Evaluation I - operation counts\n";
    std::cout << "4. Performance Evaluation II - wall-clock time\n";
    std::cout << "5. Extension I - Hybrid Strassen\n";
    std::cout << "6. Extension II - arbitrary matrix sizes\n";
    std::cout << "0. Exit\n\n";
    std::cout << "Choice: ";
}

void runCorrectnessTests() {
    std::cout << "\n=== Built-in correctness tests ===\n";

    Matrix A = {
        {1, 2},
        {3, 4}
    };
    Matrix B = {
        {5, 6},
        {7, 8}
    };

    long long multiplications = 0;
    long long additions = 0;
    Matrix C = directMultiply(A, B, multiplications, additions);

    std::cout << "A =\n";
    printMatrix(A);
    std::cout << "B =\n";
    printMatrix(B);
    std::cout << "C = A * B =\n";
    printMatrix(C);

    std::cout << "2x2 counters:\n";
    std::cout << "multiplications = " << multiplications << '\n';
    std::cout << "additions = " << additions << '\n';
    std::cout << "total operations = " << (multiplications + additions) << '\n';

    bool exampleOk = (C[0][0] == 19 && C[0][1] == 22 &&
                      C[1][0] == 43 && C[1][1] == 50 &&
                      multiplications == 8 && additions == 4);
    if (exampleOk) {
        std::cout << "2x2 example: PASS\n";
    } else {
        std::cout << "2x2 example: FAIL\n";
    }

    std::cout << "\nCount checks for small n:\n";
    bool countsOk = true;
    for (int n = 1; n <= 5; n++) {
        Matrix X(n, std::vector<long long>(n, 1));
        Matrix Y(n, std::vector<long long>(n, 2));
        long long m = 0;
        long long a = 0;
        directMultiply(X, Y, m, a);

        long long expectedMult = static_cast<long long>(n) * n * n;
        long long expectedAdd = static_cast<long long>(n) * n * (n - 1);

        std::cout << "n = " << n
                  << ": mult = " << m << " (expected " << expectedMult << ")"
                  << ", add = " << a << " (expected " << expectedAdd << ")\n";

        if (m != expectedMult || a != expectedAdd) {
            countsOk = false;
        }
    }

    if (countsOk) {
        std::cout << "count formulas: PASS\n";
    } else {
        std::cout << "count formulas: FAIL\n";
    }

    std::cout << "\n=== Strassen tests ===\n";

    // n = 1
    Matrix A1 = {{3}};
    Matrix B1 = {{4}};
    long long sMult1 = 0;
    long long sAdd1 = 0;
    Matrix C1 = strassenMultiply(A1, B1, sMult1, sAdd1);
    bool strassen1Ok = (C1[0][0] == 12 && sMult1 == 1 && sAdd1 == 0);
    std::cout << "n = 1: C = " << C1[0][0]
              << ", mult = " << sMult1
              << ", add/sub = " << sAdd1
              << (strassen1Ok ? " PASS\n" : " FAIL\n");

    // n = 2, same A and B as the direct 2x2 example
    long long sMult2 = 0;
    long long sAdd2 = 0;
    Matrix C2 = strassenMultiply(A, B, sMult2, sAdd2);
    std::cout << "n = 2 Strassen C =\n";
    printMatrix(C2);
    std::cout << "multiplications = " << sMult2 << '\n';
    std::cout << "additions/subtractions = " << sAdd2 << '\n';
    std::cout << "total operations = " << (sMult2 + sAdd2) << '\n';
    bool strassen2Ok = (C2[0][0] == 19 && C2[0][1] == 22 &&
                        C2[1][0] == 43 && C2[1][1] == 50 &&
                        sMult2 == 7 && sAdd2 == 18);
    std::cout << (strassen2Ok ? "n = 2 Strassen: PASS\n" : "n = 2 Strassen: FAIL\n");

    // n = 4: compare Direct vs Strassen, check operation counts
    int n4 = 4;
    Matrix A4(n4, std::vector<long long>(n4));
    Matrix B4(n4, std::vector<long long>(n4));
    for (int i = 0; i < n4; i++) {
        for (int j = 0; j < n4; j++) {
            A4[i][j] = i + j + 1;
            B4[i][j] = (i + 1) * (j + 1);
        }
    }
    long long dMult4 = 0;
    long long dAdd4 = 0;
    long long sMult4 = 0;
    long long sAdd4 = 0;
    Matrix direct4 = directMultiply(A4, B4, dMult4, dAdd4);
    Matrix strassen4 = strassenMultiply(A4, B4, sMult4, sAdd4);
    bool strassen4Ok = matricesEqual(direct4, strassen4) &&
                       sMult4 == 49 && sAdd4 == 198;
    std::cout << "n = 4: mult = " << sMult4 << " (expected 49)"
              << ", add/sub = " << sAdd4 << " (expected 198)"
              << ", total = " << (sMult4 + sAdd4) << " (expected 247)\n";
    std::cout << (strassen4Ok ? "n = 4 Strassen: PASS\n" : "n = 4 Strassen: FAIL\n");

    // n = 8: compare Direct vs Strassen, check operation counts
    int n8 = 8;
    Matrix A8(n8, std::vector<long long>(n8));
    Matrix B8(n8, std::vector<long long>(n8));
    for (int i = 0; i < n8; i++) {
        for (int j = 0; j < n8; j++) {
            A8[i][j] = i - j;
            B8[i][j] = 2 * i + j;
        }
    }
    long long dMult8 = 0;
    long long dAdd8 = 0;
    long long sMult8 = 0;
    long long sAdd8 = 0;
    Matrix direct8 = directMultiply(A8, B8, dMult8, dAdd8);
    Matrix strassen8 = strassenMultiply(A8, B8, sMult8, sAdd8);
    bool strassen8Ok = matricesEqual(direct8, strassen8) &&
                       sMult8 == 343 && sAdd8 == 1674;
    std::cout << "n = 8: mult = " << sMult8 << " (expected 343)"
              << ", add/sub = " << sAdd8 << " (expected 1674)"
              << ", total = " << (sMult8 + sAdd8) << " (expected 2017)\n";
    std::cout << (strassen8Ok ? "n = 8 Strassen: PASS\n" : "n = 8 Strassen: FAIL\n");

    for (int cutoff : {1, 2, 4}) {
        long long hybridMult = 0, hybridAdd = 0;
        Matrix hybrid = hybridMultiply(A8, B8, hybridMult, hybridAdd, cutoff);
        Matrix runtimeHybrid = hybridMultiplyRuntime(A8, B8, cutoff);
        std::cout << "n = 8 Hybrid cutoff " << cutoff << ": "
                  << (matricesEqual(direct8, hybrid) &&
                      matricesEqual(hybrid, runtimeHybrid) ? "PASS\n" : "FAIL\n");
    }
}

int main(int argc, char* argv[]) {
    if (argc == 2 && std::string(argv[1]) == "--tests") {
        runCorrectnessTests();
        return 0;
    }

    while (true) {
        printMenu();

        int choice = 0;
        std::cin >> choice;

        if (choice == 0) {
            break;
        }

        if (choice == 3) {
            runOperationCountExperiment();
            continue;
        }

        if (choice == 4) {
            runRuntimeExperiment();
            continue;
        }

        if (choice == 5) {
            runHybridExtension();
            continue;
        }

        if (choice == 6) {
            runArbitraryExtension();
            continue;
        }

        int n = 0;
        Matrix A;
        Matrix B;
        bool haveInput = false;

        if (choice == 1) {
            readInteractive(n, A, B);
            haveInput = true;
        } else if (choice == 2) {
            std::string filename;
            std::cout << "Enter input file name: ";
            std::cin >> filename;
            haveInput = readFromFile(filename, n, A, B);
        } else {
            std::cout << "Invalid choice.\n";
            continue;
        }

        if (haveInput) {
            processOneInput(n, A, B);
        }

        std::cout << "\nProcess another input? (y/n): ";
        char again = 'n';
        std::cin >> again;
        if (again != 'y' && again != 'Y') {
            break;
        }
    }

    return 0;
}
