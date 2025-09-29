set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(CUDAToolkit 12.6 REQUIRED)
set(CMAKE_CUDA_ARCHITECTURES 75 86 89 90)

add_executable(walker walker.cu)

target_link_libraries(walker CUDA::cudart)
target_include_directories(walker PRIVATE ${CUDAToolkit_INCLUDE_DIRS})

set_target_properties(walker PROPERTIES
    CUDA_SEPARABLE_COMPILATION ON
    CUDA_RESOLVE_DEVICE_SYMBOLS ON
)

target_compile_options(walker PRIVATE
    $<$<COMPILE_LANGUAGE:CUDA>:-O3 --source-in-ptx -lineinfo>
    $<$<COMPILE_LANGUAGE:CXX>:-O3>
)