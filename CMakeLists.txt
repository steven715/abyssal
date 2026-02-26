cmake_minimum_required(VERSION 3.20)
project(abyssal)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(spdlog CONFIG REQUIRED)

add_subdirectory(mylib)
add_subdirectory(example)

option(ABYSSAL_BUILD_TESTS "Build test suite" ON)

if(ABYSSAL_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
