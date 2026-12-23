#include <vector>

export module matrix_ops;

export void multiplyLocal(const double* localA, const double* B,
    double* localC, int localRows, int N) {
    for (int i = 0; i < localRows; ++i) {
        for (int j = 0; j < N; ++j) {
            double sum = 0.0;
            for (int k = 0; k < N; ++k)
                sum += localA[static_cast<size_t>(i) * N + k] *
                B[static_cast<size_t>(k) * N + j];
            localC[static_cast<size_t>(i) * N + j] = sum;
        }
    }
}