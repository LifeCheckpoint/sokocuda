set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

# CLI11
FetchContent_Declare(
    CLI11
    GIT_REPOSITORY https://github.com/CLIUtils/CLI11.git
    GIT_TAG v2.5.0
)

# Jinja2C++
FetchContent_Declare(
    Jinja2Cpp
    GIT_REPOSITORY https://github.com/jinja2cpp/Jinja2Cpp.git
    GIT_TAG 1.3.2
)

FetchContent_MakeAvailable(CLI11)
FetchContent_MakeAvailable(Jinja2Cpp)

add_executable(map_builder builder.cpp)

target_link_libraries(map_builder PRIVATE CLI11::CLI11 jinja2cpp)
target_include_directories(map_builder PRIVATE ${jinja2cpp_SOURCE_DIR}/include)