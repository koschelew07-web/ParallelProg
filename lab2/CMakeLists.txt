cmake_minimum_required(VERSION 4.3)

project(MatrixLab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_SCAN_FOR_MODULES ON)

find_package(OpenMP REQUIRED)

add_executable(matrix_mul)

target_sources(matrix_mul PRIVATE
    cpp/main.cpp
)

target_sources(matrix_mul
    PUBLIC FILE_SET CXX_MODULES FILES
        cpp/matrix_io.cppm
        cpp/matrix_ops.cppm
)

target_link_libraries(matrix_mul PRIVATE OpenMP::OpenMP_CXX)