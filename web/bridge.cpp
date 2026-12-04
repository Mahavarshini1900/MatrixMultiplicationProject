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

// The browser sends one ordinary input: n, then A, then B.
// A static string keeps the reply valid until the next click on Multiply.
extern "C" const char* multiply_matrices(const char* input, int method) {
    static std::string reply;
    if (input == nullptr || method < 0 || method > 4) {
        reply = "{\"error\":\"Invalid request.\"}";
        return reply.c_str();
    }

    std::istringstream in(input);
    int n = 0;
    if (!(in >> n) || n < 1 || n > 128) {
        reply = "{\"error\":\"Choose a matrix size from 1 to 128.\"}";
        return reply.c_str();
    }
    if ((method == 1 || method == 2) && !isPowerOfTwo(n)) {
        reply = "{\"error\":\"Pure Strassen and Hybrid need a power-of-two size. Try a padding method.\"}";
        return reply.c_str();
    }

    Matrix A(n, std::vector<long long>(n));
    Matrix B(n, std::vector<long long>(n));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (!(in >> A[i][j]) || A[i][j] < 1 || A[i][j] > 1000) {
                reply = "{\"error\":\"Matrix A needs n squared positive integers, each at most 1000.\"}";
                return reply.c_str();
            }
        }
    }
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (!(in >> B[i][j]) || B[i][j] < 1 || B[i][j] > 1000) {
                reply = "{\"error\":\"Matrix B needs n squared positive integers, each at most 1000.\"}";
                return reply.c_str();
            }
        }
    }
    std::string extra;
    if (in >> extra) {
        reply = "{\"error\":\"Remove extra values after matrix B.\"}";
        return reply.c_str();
    }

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
