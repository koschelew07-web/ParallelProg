#include <vector>

export module matrix_ops;

import matrix_io;

export Matrix multiplyMatrices(const Matrix& A, const Matrix& B) {
    int N = static_cast<int>(A.size());
    Matrix C(N, std::vector<double>(N, 0.0));

#pragma omp parallel for schedule(static)
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            double sum = 0.0;
            for (int k = 0; k < N; ++k) {
                sum += A[i][k] * B[k][j];
            }
            C[i][j] = sum;
        }
    }
    return C;
}