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

## Dependencies

Managed via vcpkg (`vcpkg.json`). The only direct dependency is **spdlog**.

## Architecture

- **`mylib/`** — The logging library (static library target `mylib`)
  - `logger.h` — Public API: `LoggerConfig` struct, `LogLevel` enum, `init_logger()`, `shutdown_logger()`, `log_*()` and `log_*_fmt()` functions. All in `mylib` namespace.
  - `logger.cpp` — Implementation using global state (`g_logger`, `g_initialized`). Sets up spdlog with rotating file sink + optional console color sink, either async (thread pool) or sync. Auto-initializes with defaults via `ensure_initialized()` if `init_logger()` wasn't called explicitly.
- **`example/`** — Example executable (`logger_example`) linking against `mylib`, demonstrating all API features.

## Key Design Details

- All public API is in the `mylib` namespace
- Async mode uses spdlog's thread pool with configurable queue size (default 8192)
- File rotation defaults: 10MB max size, 5 rotated files
- Comments in source are in Chinese
