#pragma once
#include <string>
#include <memory>
#include <spdlog/fmt/fmt.h>

namespace abyssal
{

    // 日志级别
    enum class LogLevel
    {
        Trace,
        Debug,
        Info,
        Warn,
        Error,
        Critical
    };

    // Logger 配置
    struct LoggerConfig
    {
        std::string log_file_path = "logs/app.log";
        size_t max_file_size = 10 * 1024 * 1024; // 10MB
        size_t max_files = 5;                    // 最多保留5个日志文件
        LogLevel level = LogLevel::Info;
        bool async_logging = true;      // 启用非阻塞异步日志
        size_t async_queue_size = 8192; // 异步队列大小
        bool console_output = true;     // 同时输出到控制台
    };

    // 初始化 logger（必须在使用前调用）
    void init_logger(const LoggerConfig &config = LoggerConfig());

    // 关闭 logger（程序退出前调用，确保所有日志写入完成）
    void shutdown_logger();

    // 设置日志级别
    void set_log_level(LogLevel level);

    // 日志记录函数（非阻塞，自动捕获调用位置）
    void log_trace(const std::string &message, const char *file = __builtin_FILE(), int line = __builtin_LINE());
    void log_debug(const std::string &message, const char *file = __builtin_FILE(), int line = __builtin_LINE());
    void log_info(const std::string &message, const char *file = __builtin_FILE(), int line = __builtin_LINE());
    void log_warn(const std::string &message, const char *file = __builtin_FILE(), int line = __builtin_LINE());
    void log_error(const std::string &message, const char *file = __builtin_FILE(), int line = __builtin_LINE());
    void log_critical(const std::string &message, const char *file = __builtin_FILE(), int line = __builtin_LINE());

    // 带格式化的日志宏（正确捕获调用位置）
#define ABYSSAL_LOG_INFO_FMT(format, ...) abyssal::log_info(fmt::format(fmt::runtime(format), __VA_ARGS__))
#define ABYSSAL_LOG_ERROR_FMT(format, ...) abyssal::log_error(fmt::format(fmt::runtime(format), __VA_ARGS__))
#define ABYSSAL_LOG_WARN_FMT(format, ...) abyssal::log_warn(fmt::format(fmt::runtime(format), __VA_ARGS__))
#define ABYSSAL_LOG_DEBUG_FMT(format, ...) abyssal::log_debug(fmt::format(fmt::runtime(format), __VA_ARGS__))

    // 带格式化的日志函数（注意：源文件位置将显示为 logger.h，如需正确位置请使用上方的 ABYSSAL_LOG_*_FMT 宏）
    template <typename... Args>
    void log_info_fmt(const std::string &format, Args &&...args)
    {
        log_info(fmt::format(fmt::runtime(format), std::forward<Args>(args)...));
    }

    template <typename... Args>
    void log_error_fmt(const std::string &format, Args &&...args)
    {
        log_error(fmt::format(fmt::runtime(format), std::forward<Args>(args)...));
    }

    template <typename... Args>
    void log_warn_fmt(const std::string &format, Args &&...args)
    {
        log_warn(fmt::format(fmt::runtime(format), std::forward<Args>(args)...));
    }

    template <typename... Args>
    void log_debug_fmt(const std::string &format, Args &&...args)
    {
        log_debug(fmt::format(fmt::runtime(format), std::forward<Args>(args)...));
    }

}
