cmake_minimum_required(VERSION 3.20)
project(MatrixLabCUDA LANGUAGES CXX CUDA)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CUDA_STANDARD 17)
find_package(CUDAToolkit REQUIRED)


add_executable(matrix_mul_cuda cpp/main.cpp cpp/matrix_ops.cu cpp/matrix_io.cpp)
target_link_libraries(matrix_mul_cuda PRIVATE CUDA::cudart)
set_target_properties(matrix_mul_cuda PROPERTIES CUDA_SEPARABLE_COMPILATION ON)