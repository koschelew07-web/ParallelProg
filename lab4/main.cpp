#include <cuda_runtime.h>
#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <iomanip>
#include <cmath>

import matrix_io;

using std::chrono::high_resolution_clock;
using std::chrono::duration_cast;
using std::chrono::microseconds;

// Объявления ядер (или вынесите в заголовок)
__global__ void matMulSimple(const double* A, const double* B, double* C, int N);
__global__ void matMulTiled(const double* A, const double* B, double* C, int N);

int main(int argc, char* argv[]) {
    std::string fileA = "matrix_A.txt";
    std::string fileB = "matrix_B.txt";
    std::string fileC = "matrix_C.txt";
    int BX = 16, BY = 16;

    if (argc > 3) {
        fileA = argv[1];
        fileB = argv[2];
        fileC = argv[3];
    }
    if (argc > 5) {
        BX = std::stoi(argv[4]);
        BY = std::stoi(argv[5]);
    }

    int N = 0;
    Matrix A = readMatrix(fileA, N);
    int NB = 0;
    Matrix B = readMatrix(fileB, NB);
    if (N != NB) {
        std::cerr << "Ошибка: размеры матриц не совпадают!\n";
        return 1;
    }

    size_t bytes = static_cast<size_t>(N) * N * sizeof(double);
    double* dA, * dB, * dC;
    cudaMalloc(&dA, bytes);
    cudaMalloc(&dB, bytes);
    cudaMalloc(&dC, bytes);
    cudaMemcpy(dA, A.data(), bytes, cudaMemcpyHostToDevice);
    cudaMemcpy(dB, B.data(), bytes, cudaMemcpyHostToDevice);

    dim3 block(BX, BY);
    dim3 grid((N + BX - 1) / BX, (N + BY - 1) / BY);

    // прогрев
    matMulSimple << <grid, block >> > (dA, dB, dC, N);
    cudaDeviceSynchronize();

    auto start = high_resolution_clock::now();
    matMulSimple << <grid, block >> > (dA, dB, dC, N);
    cudaDeviceSynchronize();
    auto end = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(end - start).count();

    Matrix C(static_cast<size_t>(N) * N);
    cudaMemcpy(C.data(), dC, bytes, cudaMemcpyDeviceToHost);

    writeMatrix(fileC, C, N);

    double ops = 2.0 * N * N * N;
    std::cout << "N=" << N
        << " block=" << BX << "x" << BY
        << " time_us=" << duration
        << " ops=" << std::scientific << ops
        << " GFLOPS=" << std::fixed << std::setprecision(3)
        << (ops / (duration / 1e6)) / 1e9 << "\n";

    cudaFree(dA); cudaFree(dB); cudaFree(dC);
    return 0;
}