cmake_minimum_required(VERSION 3.20)
project(MatrixLabMPI LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_SCAN_FOR_MODULES ON)

find_package(MPI REQUIRED)

add_executable(matrix_mul_mpi cpp/main.cpp)

target_sources(matrix_mul_mpi
    PUBLIC FILE_SET CXX_MODULES FILES
        cpp/matrix_io.cppm
        cpp/matrix_ops.cppm
)

target_link_libraries(matrix_mul_mpi PRIVATE MPI::MPI_CXX)