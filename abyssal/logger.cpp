#include "logger.h"
#include <spdlog/spdlog.h>
#include <spdlog/async.h>
#include <spdlog/sinks/rotating_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <filesystem>
#include <vector>

namespace abyssal
{

    namespace
    {
        std::shared_ptr<spdlog::logger> g_logger = nullptr;
        bool g_initialized = false;
    }

    // 将自定义 LogLevel 转换为 spdlog::level::level_enum
    spdlog::level::level_enum to_spdlog_level(LogLevel level)
    {
        switch (level)
        {
        case LogLevel::Trace:
            return spdlog::level::trace;
        case LogLevel::Debug:
            return spdlog::level::debug;
        case LogLevel::Info:
            return spdlog::level::info;
        case LogLevel::Warn:
            return spdlog::level::warn;
        case LogLevel::Error:
            return spdlog::level::err;
        case LogLevel::Critical:
            return spdlog::level::critical;
        default:
            return spdlog::level::info;
        }
    }

    void init_logger(const LoggerConfig &config)
    {
        if (g_initialized)
        {
            spdlog::warn("Logger already initialized, skipping...");
            return;
        }

        try
        {
            // 确保日志目录存在
            std::filesystem::path log_path(config.log_file_path);
            if (log_path.has_parent_path())
            {
                std::filesystem::create_directories(log_path.parent_path());
            }

            std::vector<spdlog::sink_ptr> sinks;

            // 创建文件 sink（带轮转）
            auto file_sink = std::make_shared<spdlog::sinks::rotating_file_sink_mt>(
                config.log_file_path,
                config.max_file_size,
                config.max_files);
            file_sink->set_pattern("[%Y-%m-%d %H:%M:%S.%f] [%l] [thread %t] [%s:%#] %v");
            sinks.push_back(file_sink);

            // 如果启用控制台输出，添加控制台 sink
            if (config.console_output)
            {
                auto console_sink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
                console_sink->set_pattern("[%Y-%m-%d %H:%M:%S.%f] [%^%l%$] [%s:%#] %v");
                sinks.push_back(console_sink);
            }

            // 创建 logger
            if (config.async_logging)
            {
                // 初始化异步日志的线程池
                spdlog::init_thread_pool(config.async_queue_size, 1);

                // 创建异步 logger
                g_logger = std::make_shared<spdlog::async_logger>(
                    "abyssal_async_logger",
                    sinks.begin(),
                    sinks.end(),
                    spdlog::thread_pool(),
                    spdlog::async_overflow_policy::block);
            }
            else
            {
                // 创建同步 logger
                g_logger = std::make_shared<spdlog::logger>("abyssal_logger", sinks.begin(), sinks.end());
            }

            // 设置日志级别
            g_logger->set_level(to_spdlog_level(config.level));

            // 设置刷新策略（错误及以上级别自动刷新）
            g_logger->flush_on(spdlog::level::err);

            // 注册为默认 logger
            spdlog::set_default_logger(g_logger);

            g_initialized = true;

            spdlog::info("Logger initialized successfully (async: {}, file: {})",
                         config.async_logging, config.log_file_path);
        }
        catch (const std::exception &ex)
        {
            fprintf(stderr, "Failed to initialize logger: %s\n", ex.what());
            throw;
        }
    }

    void shutdown_logger()
    {
        if (!g_initialized)
        {
            return;
        }

        spdlog::info("Shutting down logger...");

        // 刷新所有待处理的日志
        if (g_logger)
        {
            g_logger->flush();
        }

        // 关闭所有 logger
        spdlog::shutdown();

        g_logger.reset();
        g_initialized = false;
    }

    void set_log_level(LogLevel level)
    {
        if (!g_initialized)
        {
            fprintf(stderr, "Logger not initialized, call init_logger() first\n");
            return;
        }

        if (g_logger)
        {
            g_logger->set_level(to_spdlog_level(level));
        }
    }

    // 辅助函数：确保 logger 已初始化
    inline void ensure_initialized()
    {
        if (!g_initialized)
        {
            // 使用默认配置自动初始化
            init_logger();
        }
    }

    void log_trace(const std::string &message, const char *file, int line)
    {
        ensure_initialized();
        if (g_logger)
            g_logger->log(spdlog::source_loc{file, line, ""}, spdlog::level::trace, message);
    }

    void log_debug(const std::string &message, const char *file, int line)
    {
        ensure_initialized();
        if (g_logger)
            g_logger->log(spdlog::source_loc{file, line, ""}, spdlog::level::debug, message);
    }

    void log_info(const std::string &message, const char *file, int line)
    {
        ensure_initialized();
        if (g_logger)
            g_logger->log(spdlog::source_loc{file, line, ""}, spdlog::level::info, message);
    }

    void log_warn(const std::string &message, const char *file, int line)
    {
        ensure_initialized();
        if (g_logger)
            g_logger->log(spdlog::source_loc{file, line, ""}, spdlog::level::warn, message);
    }

    void log_error(const std::string &message, const char *file, int line)
    {
        ensure_initialized();
        if (g_logger)
            g_logger->log(spdlog::source_loc{file, line, ""}, spdlog::level::err, message);
    }

    void log_critical(const std::string &message, const char *file, int line)
    {
        ensure_initialized();
        if (g_logger)
            g_logger->log(spdlog::source_loc{file, line, ""}, spdlog::level::critical, message);
    }

}
