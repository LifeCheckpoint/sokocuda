set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 包含 FetchContent 模块
include(FetchContent)

# 声明 CLI11 库
FetchContent_Declare(
    CLI11
    GIT_REPOSITORY https://github.com/CLIUtils/CLI11.git
    GIT_TAG v2.5.0
)

FetchContent_MakeAvailable(CLI11)

add_executable(SokoCUDA sokomap.cpp)

target_link_libraries(SokoCUDA PRIVATE CLI11::CLI11)
