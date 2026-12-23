#include <mpi.h>
#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <iomanip>
#include <cmath>

import matrix_io;
import matrix_ops;

using std::chrono::high_resolution_clock;
using std::chrono::duration_cast;
using std::chrono::microseconds;

int main(int argc, char* argv[]) {
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    std::string fileA = "matrix_A.txt";
    std::string fileB = "matrix_B.txt";
    std::string fileC = "matrix_C.txt";
    if (argc > 3) {
        fileA = argv[1];
        fileB = argv[2];
        fileC = argv[3];
    }

    int N = 0;
    Matrix A, B;
    if (rank == 0) {
        A = readMatrix(fileA, N);
        int NB = 0;
        B = readMatrix(fileB, NB);
        if (N != NB) {
            std::cerr << "Ошибка: размеры матриц не совпадают!\n";
            MPI_Abort(MPI_COMM_WORLD, 1);
        }
    }

    // Рассылаем N всем процессам
    MPI_Bcast(&N, 1, MPI_INT, 0, MPI_COMM_WORLD);

    // Рассылаем B всем процессам целиком
    if (rank != 0) B.resize(static_cast<size_t>(N) * N);
    MPI_Bcast(B.data(), N * N, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    // Разбиение строк: первые (N % size) процессов получают на 1 строку больше
    int base = N / size;
    int rem = N % size;
    int localRows = base + (rank < rem ? 1 : 0);
    int offset = rank * base + std::min(rank, rem);

    std::vector<int> counts(size), displs(size);
    for (int r = 0; r < size; ++r) {
        counts[r] = (base + (r < rem ? 1 : 0)) * N;
        displs[r] = (r * base + std::min(r, rem)) * N;
    }

    Matrix localA(static_cast<size_t>(localRows) * N);
    MPI_Scatterv(A.data(), counts.data(), displs.data(), MPI_DOUBLE,
        localA.data(), localRows * N, MPI_DOUBLE,
        0, MPI_COMM_WORLD);

    Matrix localC(static_cast<size_t>(localRows) * N, 0.0);

    MPI_Barrier(MPI_COMM_WORLD);
    auto start = high_resolution_clock::now();

    multiplyLocal(localA.data(), B.data(), localC.data(), localRows, N);

    MPI_Barrier(MPI_COMM_WORLD);
    auto end = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(end - start).count();

    // Собираем C на процессе 0
    Matrix C;
    if (rank == 0) C.resize(static_cast<size_t>(N) * N);
    MPI_Gatherv(localC.data(), localRows * N, MPI_DOUBLE,
        C.data(), counts.data(), displs.data(), MPI_DOUBLE,
        0, MPI_COMM_WORLD);

    if (rank == 0) {
        writeMatrix(fileC, C, N);
        double ops = 2.0 * N * N * N;
        std::cout << "N=" << N
            << " procs=" << size
            << " time_us=" << duration
            << " ops=" << std::scientific << ops
            << " GFLOPS=" << std::fixed << std::setprecision(3)
            << (ops / (duration / 1e6)) / 1e9 << "\n";
    }

    MPI_Finalize();
    return 0;
}