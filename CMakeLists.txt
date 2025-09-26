cmake_minimum_required(VERSION 3.20 FATAL_ERROR)

set(CUDA_TOOLKIT_ROOT_DIR /usr/local/cuda-12.6)
set(CMAKE_CUDA_COMPILER /usr/local/cuda-12.6/bin/nvcc)

project(SokoCUDA VERSION 1.0.0 LANGUAGES CXX CUDA)

add_subdirectory(map_builder)
add_subdirectory(walker)