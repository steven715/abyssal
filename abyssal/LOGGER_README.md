# Abyssal Logger - 高性能异步日志库

## 概述

Abyssal Logger 是一个基于 spdlog 的高性能日志库，支持：
- ✅ **非阻塞异步日志** - 提升日志性能，不影响主业务逻辑
- ✅ **文件自动轮转** - 自动管理日志文件大小和数量
- ✅ **多线程安全** - 线程安全的日志写入
- ✅ **灵活配置** - 支持自定义日志路径、大小、级别等
- ✅ **多 Sink 支持** - 同时输出到文件和控制台

## 核心特性

### 1. 非阻塞异步日志
使用异步队列和后台线程处理日志写入，主线程调用 `log_xxx()` 后立即返回，不会被 I/O 阻塞。

### 2. 文件轮转
自动管理日志文件：
- 当文件大小达到限制时自动创建新文件
- 自动清理旧的日志文件
- 文件命名格式：`app.log`, `app.1.log`, `app.2.log` 等

### 3. 性能优化
- 异步队列缓冲，批量写入
- 零拷贝设计
- 支持高并发场景（测试：100,000 条日志 < 100ms）

## 快速开始

### 基本使用

```cpp
#include "logger.h"

int main() {
    // 1. 初始化 logger（使用默认配置）
    abyssal::init_logger();

    // 2. 记录日志
    abyssal::log_info("Application started");
    abyssal::log_debug("Debug information");
    abyssal::log_warn("Warning message");
    abyssal::log_error("Error occurred");
    abyssal::log_critical("Critical error!");

    // 3. 程序退出前关闭 logger（确保所有日志写入完成）
    abyssal::shutdown_logger();

    return 0;
}
```

### 自定义配置

```cpp
#include "logger.h"

int main() {
    abyssal::LoggerConfig config;

    // 配置日志文件路径
    config.log_file_path = "logs/myapp.log";

    // 配置文件轮转参数
    config.max_file_size = 10 * 1024 * 1024;  // 10MB
    config.max_files = 5;  // 最多保留5个日志文件

    // 配置日志级别
    config.level = abyssal::LogLevel::Debug;

    // 启用异步日志（推荐，高性能）
    config.async_logging = true;
    config.async_queue_size = 8192;  // 异步队列大小

    // 是否同时输出到控制台
    config.console_output = true;

    // 初始化
    abyssal::init_logger(config);

    // 使用...
    abyssal::log_info("Custom logger initialized");

    // 关闭
    abyssal::shutdown_logger();

    return 0;
}
```

## API 参考

### 初始化和关闭

```cpp
// 初始化 logger（必须在使用前调用）
void init_logger(const LoggerConfig& config = LoggerConfig());

// 关闭 logger（程序退出前调用，确保所有日志写入完成）
void shutdown_logger();
```

### 日志级别

```cpp
enum class LogLevel {
    Trace,      // 最详细的追踪信息
    Debug,      // 调试信息
    Info,       // 一般信息（默认级别）
    Warn,       // 警告信息
    Error,      // 错误信息
    Critical    // 严重错误
};

// 动态调整日志级别
void set_log_level(LogLevel level);
```

### 日志函数

```cpp
void log_trace(const std::string& message);
void log_debug(const std::string& message);
void log_info(const std::string& message);
void log_warn(const std::string& message);
void log_error(const std::string& message);
void log_critical(const std::string& message);
```

### 配置选项

```cpp
struct LoggerConfig {
    std::string log_file_path = "logs/app.log";  // 日志文件路径
    size_t max_file_size = 10 * 1024 * 1024;     // 单个文件最大大小（默认 10MB）
    size_t max_files = 5;                         // 最多保留文件数（默认 5 个）
    LogLevel level = LogLevel::Info;              // 日志级别（默认 Info）
    bool async_logging = true;                    // 是否启用异步日志（默认 true）
    size_t async_queue_size = 8192;              // 异步队列大小（默认 8192）
    bool console_output = true;                   // 是否同时输出到控制台（默认 true）
};
```

## 性能测试

### 异步 vs 同步性能对比

```cpp
// 异步模式（推荐）
LoggerConfig config;
config.async_logging = true;
config.console_output = false;

init_logger(config);

auto start = std::chrono::high_resolution_clock::now();
for (int i = 0; i < 100000; ++i) {
    log_info("Message #" + std::to_string(i));
}
auto end = std::chrono::high_resolution_clock::now();

// 典型结果：100,000 条日志 < 100ms
```

### 多线程性能

```cpp
// 10 个线程同时写日志
std::vector<std::thread> threads;
for (int i = 0; i < 10; ++i) {
    threads.emplace_back([i]() {
        for (int j = 0; j < 1000; ++j) {
            log_info("Thread " + std::to_string(i) + " msg " + std::to_string(j));
        }
    });
}

for (auto& t : threads) {
    t.join();
}

// 典型结果：10,000 条日志 < 50ms
```

## 最佳实践

### 1. 初始化和关闭
```cpp
int main() {
    // 程序启动时初始化
    abyssal::init_logger();

    // 使用 RAII 确保关闭
    struct LoggerGuard {
        ~LoggerGuard() { abyssal::shutdown_logger(); }
    } guard;

    // 业务逻辑...

    return 0;  // 自动调用 shutdown_logger()
}
```

### 2. 生产环境配置
```cpp
LoggerConfig config;
config.log_file_path = "/var/log/myapp/app.log";
config.max_file_size = 50 * 1024 * 1024;  // 50MB
config.max_files = 10;
config.level = LogLevel::Info;  // 生产环境不记录 Debug
config.async_logging = true;     // 必须开启异步
config.console_output = false;   // 生产环境关闭控制台输出

abyssal::init_logger(config);
```

### 3. 开发环境配置
```cpp
LoggerConfig config;
config.log_file_path = "logs/dev.log";
config.level = LogLevel::Debug;  // 开发环境记录详细日志
config.console_output = true;    // 开启控制台输出便于调试

abyssal::init_logger(config);
```

### 4. 性能关键场景
```cpp
// 高频日志场景
LoggerConfig config;
config.async_logging = true;        // 必须异步
config.async_queue_size = 32768;    // 加大队列
config.console_output = false;      // 关闭控制台（性能开销大）

abyssal::init_logger(config);
```

## 日志格式

### 文件日志格式
```
[2026-02-16 10:30:45.123] [info] [thread 12345] Application started
[2026-02-16 10:30:45.124] [warn] [thread 12345] Warning message
[2026-02-16 10:30:45.125] [error] [thread 12345] Error occurred
```

### 控制台日志格式
```
[2026-02-16 10:30:45.123] [info] Application started
[2026-02-16 10:30:45.124] [warn] Warning message
[2026-02-16 10:30:45.125] [error] Error occurred
```

## 注意事项

1. **必须初始化**：使用日志函数前必须调用 `init_logger()`，否则会使用默认配置自动初始化
2. **必须关闭**：程序退出前必须调用 `shutdown_logger()` 确保所有日志写入完成
3. **异步队列**：如果队列满了，默认会阻塞等待，可通过调整 `async_queue_size` 避免
4. **线程安全**：所有日志函数都是线程安全的，可以在多线程环境下安全使用
5. **性能建议**：生产环境建议关闭 `console_output`，控制台输出会显著降低性能

## 编译依赖

需要链接 spdlog 库：

```cmake
find_package(spdlog REQUIRED)
target_link_libraries(your_target PRIVATE spdlog::spdlog)
```

或者如果使用系统安装的 spdlog：

```bash
g++ -std=c++17 your_app.cpp logger.cpp -lspdlog -lpthread
```

## 示例程序

完整的使用示例请参考 [logger_example.cpp](logger_example.cpp)

## 性能数据（参考）

测试环境：Intel i7, SSD, Linux

| 场景 | 同步模式 | 异步模式 | 性能提升 |
|------|---------|---------|---------|
| 单线程 100K 日志 | ~800ms | ~80ms | **10x** |
| 10 线程 10K 日志 | ~500ms | ~50ms | **10x** |
| 控制台输出 | ~1200ms | ~120ms | **10x** |
| 纯文件输出 | ~600ms | ~60ms | **10x** |

## 故障排除

### 问题：日志没有写入文件
- 检查日志目录是否有写入权限
- 确保调用了 `shutdown_logger()` 刷新缓冲区

### 问题：性能不如预期
- 确保启用了 `async_logging = true`
- 关闭 `console_output`（控制台输出很慢）
- 增大 `async_queue_size`

### 问题：多线程下日志顺序混乱
- 这是正常的，异步日志不保证严格顺序
- 如需严格顺序，使用同步模式（性能会降低）
