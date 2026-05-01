# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

Abyssal is a C++17 async logging library built on top of spdlog. It provides a simplified API for high-performance, non-blocking logging with file rotation and optional console output. The library source lives in `abyssal/` and is built as a static library (`libabyssal.a`).

## Build Commands

Requires CMake 3.20+, GCC/G++, Ninja, and vcpkg.

Vcpkg toolchain 由 `CMakeLists.txt` 自動偵測：優先讀 `$VCPKG_ROOT`，找不到再掃 `~/vcpkg`、`/opt/vcpkg`、`/usr/local/vcpkg`、`C:/vcpkg`、`C:/dev/vcpkg`。若 vcpkg 裝在以上路徑外，請設 `VCPKG_ROOT` 或傳 `-DCMAKE_TOOLCHAIN_FILE=...`。

```bash
# Configure and build (debug)
cmake --preset debug
cmake --build --preset debug

# Configure and build (release)
cmake --preset release
cmake --build --preset release

# Run the example
./build/debug/example/logger_example
```

## Test Commands

```bash
# Build and run tests
cmake --preset debug
cmake --build --preset debug
ctest --preset all --output-on-failure

# Run specific test suite
./build/debug/tests/unit_tests --gtest_filter="InitShutdownTest.*"
```

Tests use Google Test. Single executable `unit_tests` (~22 tests) covers wrapper-layer contracts only: LogLevel enum, LoggerConfig defaults, init/shutdown lifecycle, double-init protection, auto-init, and a smoke test for all log functions. Behavior owned by spdlog (file rotation, async queue mechanics, multi-threaded correctness, formatting, console sink) is **deliberately not tested here** — that is upstream's responsibility, and re-testing it just creates churn without catching real wrapper bugs. Controlled by `ABYSSAL_BUILD_TESTS` CMake option (ON by default).

## Benchmark Commands

```bash
# Build and run benchmarks (use release — debug numbers are not meaningful)
cmake --preset release
cmake --build --preset release
./build/release/benchmarks/logger_benchmarks
```

Uses Google Benchmark. Suite measures: sync vs async throughput, level-filter early-return cost, `log_info_fmt` overhead, and async multi-thread scaling (1–8 threads). Controlled by `ABYSSAL_BUILD_BENCHMARKS` CMake option (ON by default).

## Dependencies

Managed via vcpkg (`vcpkg.json`). Dependencies: **spdlog**, **gtest** (test only), **benchmark** (benchmark only).

## Architecture

- **`abyssal/`** — The logging library (static library target `abyssal`)
  - `logger.h` — Public API: `LoggerConfig` struct, `LogLevel` enum, `init_logger()`, `shutdown_logger()`, `log_*()` and `log_*_fmt()` functions. All in `abyssal` namespace.
  - `logger.cpp` — Implementation using global state (`g_logger`, `g_initialized`). Sets up spdlog with rotating file sink + optional console color sink, either async (thread pool) or sync. Auto-initializes with defaults via `ensure_initialized()` if `init_logger()` wasn't called explicitly.
- **`example/`** — Example executable (`logger_example`) linking against `abyssal`, demonstrating all API features.
- **`tests/`** — Google Test suite (wrapper contracts only)
  - `test_helpers.h` — Shared fixture (`LoggerTestFixture`) with temp-dir management.
  - `unit/test_log_level.cpp` — LogLevel enum.
  - `unit/test_logger_config.cpp` — LoggerConfig struct defaults.
  - `unit/test_init_shutdown.cpp` — init/shutdown lifecycle, double-init guard, auto-init, all-functions smoke test.
- **`benchmarks/`** — Google Benchmark suite (`logger_benchmarks`) for measuring throughput and scaling. Build separately with the release preset for meaningful numbers.

## Key Design Details

- All public API is in the `abyssal` namespace
- Async mode uses spdlog's thread pool with configurable queue size (default 8192)
- File rotation defaults: 10MB max size, 5 rotated files
- Comments in source are in Chinese
