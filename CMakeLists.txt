cmake_minimum_required(VERSION 3.18)

project(AdventOfCode LANGUAGES CXX)

find_package(Torch REQUIRED)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${TORCH_CXX_FLAGS}")

add_executable(2026D3GPU 2026/Code/2026D3GPU.cpp)

target_link_libraries(2026D3GPU PRIVATE "${TORCH_LIBRARIES}")
target_compile_options(2026D3GPU PRIVATE -O3)