cmake_minimum_required(VERSION 3.20)
project(abyssal)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(spdlog CONFIG REQUIRED)

add_subdirectory(abyssal)
add_subdirectory(example)

option(ABYSSAL_BUILD_TESTS "Build test suite" ON)
option(ABYSSAL_BUILD_BENCHMARKS "Build performance benchmarks" ON)

if(ABYSSAL_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

if(ABYSSAL_BUILD_BENCHMARKS)
    add_subdirectory(benchmarks)
endif()
