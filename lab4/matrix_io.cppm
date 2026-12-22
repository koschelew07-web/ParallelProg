#include <vector>
#include <string>
#include <fstream>
#include <iostream>
#include <cstdlib>
#include <iomanip>

export module matrix_io;

export using Matrix = std::vector<double>;

export Matrix readMatrix(const std::string& filename, int& N) {
    std::ifstream fin(filename);
    if (!fin.is_open()) {
        std::cerr << "Ошибка: не удалось открыть файл " << filename << "\n";
        std::exit(1);
    }
    fin >> N;
    Matrix m(static_cast<size_t>(N) * N);
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            fin >> m[static_cast<size_t>(i) * N + j];
    return m;
}

export void writeMatrix(const std::string& filename, const Matrix& m, int N) {
    std::ofstream fout(filename);
    if (!fout.is_open()) {
        std::cerr << "Ошибка: не удалось создать файл " << filename << "\n";
        std::exit(1);
    }
    fout << N << "\n";
    fout << std::fixed << std::setprecision(4);
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j)
            fout << m[static_cast<size_t>(i) * N + j] << " ";
        fout << "\n";
    }
}