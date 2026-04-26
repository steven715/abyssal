find_package(benchmark CONFIG REQUIRED)

add_executable(logger_benchmarks bench_logger.cpp)
target_link_libraries(logger_benchmarks PRIVATE
    abyssal
    benchmark::benchmark
    benchmark::benchmark_main
)
