# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

Abyssal is a C++17 async logging library built on top of spdlog. It provides a simplified API for high-performance, non-blocking logging with file rotation and optional console output. The library lives in `mylib/` and is built as a static library (`libmylib.a`).

## Build Commands

Requires CMake 3.20+, GCC/G++, and vcpkg (`$VCPKG_ROOT` must be set).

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
# Build and run all tests
cmake --preset debug
cmake --build --preset debug
ctest --preset all --output-on-failure

# Run by category
ctest --preset unit          # Unit tests only
ctest --preset integration   # Integration tests only

# Run specific test suite
./build/debug/tests/unit_tests --gtest_filter="LogFmtTest.*"
```

Tests use Google Test. Three test executables: `unit_tests` (37 tests), `integration_tests` (14 tests), `edge_tests` (10 tests). Controlled by `ABYSSAL_BUILD_TESTS` CMake option (ON by default).

## Dependencies

Managed via vcpkg (`vcpkg.json`). Dependencies: **spdlog** and **gtest** (test only).

## Architecture

- **`mylib/`** — The logging library (static library target `mylib`)
  - `logger.h` — Public API: `LoggerConfig` struct, `LogLevel` enum, `init_logger()`, `shutdown_logger()`, `log_*()` and `log_*_fmt()` functions. All in `mylib` namespace.
  - `logger.cpp` — Implementation using global state (`g_logger`, `g_initialized`). Sets up spdlog with rotating file sink + optional console color sink, either async (thread pool) or sync. Auto-initializes with defaults via `ensure_initialized()` if `init_logger()` wasn't called explicitly.
- **`example/`** — Example executable (`logger_example`) linking against `mylib`, demonstrating all API features.
- **`tests/`** — Google Test suite
  - `test_helpers.h` — Shared test fixture (`LoggerTestFixture`) with temp dir management and log file utilities.
  - `unit/` — Unit tests: LogLevel enum, LoggerConfig defaults, init/shutdown lifecycle, log functions, level control, formatted logging.
  - `integration/` — Integration tests: async/sync modes, file rotation, multi-threaded logging, console output.
  - `edge/` — Edge cases: double init, shutdown without init, auto-init, empty/long/special messages.

## Key Design Details

- All public API is in the `mylib` namespace
- Async mode uses spdlog's thread pool with configurable queue size (default 8192)
- File rotation defaults: 10MB max size, 5 rotated files
- Comments in source are in Chinese
