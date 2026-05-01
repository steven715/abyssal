cmake_minimum_required(VERSION 3.20)

# 自動尋找 vcpkg toolchain，依序嘗試：
#   1. 使用者已透過 -DCMAKE_TOOLCHAIN_FILE 指定
#   2. 環境變數 VCPKG_ROOT
#   3. 常見安裝路徑
# 若都找不到再給出明確錯誤訊息（而不是讓 find_package 噴看不懂的錯）。
if(NOT CMAKE_TOOLCHAIN_FILE AND NOT DEFINED ENV{CMAKE_TOOLCHAIN_FILE})
    set(_abyssal_vcpkg_candidates "")
    if(DEFINED ENV{VCPKG_ROOT})
        list(APPEND _abyssal_vcpkg_candidates "$ENV{VCPKG_ROOT}")
    endif()
    list(APPEND _abyssal_vcpkg_candidates
        "$ENV{HOME}/vcpkg"
        "/opt/vcpkg"
        "/usr/local/vcpkg"
        "C:/vcpkg"
        "C:/dev/vcpkg")

    foreach(_dir IN LISTS _abyssal_vcpkg_candidates)
        if(EXISTS "${_dir}/scripts/buildsystems/vcpkg.cmake")
            set(CMAKE_TOOLCHAIN_FILE "${_dir}/scripts/buildsystems/vcpkg.cmake"
                CACHE FILEPATH "Vcpkg toolchain file")
            message(STATUS "Auto-detected vcpkg at: ${_dir}")
            break()
        endif()
    endforeach()

    if(NOT CMAKE_TOOLCHAIN_FILE)
        message(FATAL_ERROR
            "找不到 vcpkg。請擇一處理：\n"
            "  - 設定環境變數 VCPKG_ROOT 指向 vcpkg 目錄\n"
            "  - 將 vcpkg 安裝到下列任一路徑：${_abyssal_vcpkg_candidates}\n"
            "  - 或手動傳入 -DCMAKE_TOOLCHAIN_FILE=<path>/scripts/buildsystems/vcpkg.cmake")
    endif()
endif()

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
