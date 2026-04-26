#include "logger.h"
#include <thread>
#include <chrono>
#include <vector>
#include <iostream>

using namespace abyssal;

int main()
{
    // 示例 1: 使用默认配置
    {
        std::cout << "=== Example 1: Default Configuration ===" << std::endl;

        // 使用默认配置初始化（异步，写入 logs/app.log）
        init_logger();

        log_info("Application started");
        log_debug("Debug information");
        log_warn("Warning message");
        log_error("Error occurred");

        // 关闭 logger
        shutdown_logger();

        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    // 示例 2: 自定义配置
    {
        std::cout << "\n=== Example 2: Custom Configuration ===" << std::endl;

        LoggerConfig config;
        config.log_file_path = "logs/custom_app.log";
        config.max_file_size = 5 * 1024 * 1024; // 5MB
        config.max_files = 3;
        config.level = LogLevel::Debug;
        config.async_logging = true;     // 启用非阻塞异步日志
        config.async_queue_size = 16384; // 更大的异步队列
        config.console_output = true;

        init_logger(config);

        log_debug("This is a debug message");
        log_info("Application initialized with custom config");
        log_warn("This is a warning");
        log_error("This is an error");
        log_critical("This is a critical error");

        shutdown_logger();

        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    // 示例 3: 高性能非阻塞日志测试
    {
        std::cout << "\n=== Example 3: High-Performance Async Logging ===" << std::endl;

        LoggerConfig config;
        config.log_file_path = "logs/performance_test.log";
        config.async_logging = true;
        config.console_output = false; // 关闭控制台输出以测试纯文件性能

        init_logger(config);

        auto start = std::chrono::high_resolution_clock::now();

        // 快速写入大量日志（非阻塞）
        for (int i = 0; i < 100000; ++i)
        {
            log_info("High-performance log message #" + std::to_string(i));
        }

        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

        std::cout << "Logged 100,000 messages in " << duration.count() << " ms" << std::endl;
        std::cout << "Average: " << (duration.count() / 100000.0) << " ms per message" << std::endl;

        // 确保所有日志写入完成
        shutdown_logger();
    }

    // 示例 4: 多线程日志测试
    {
        std::cout << "\n=== Example 4: Multi-threaded Logging ===" << std::endl;

        LoggerConfig config;
        config.log_file_path = "logs/multithread_test.log";
        config.async_logging = true;

        init_logger(config);

        auto worker = [](int thread_id)
        {
            for (int i = 0; i < 1000; ++i)
            {
                log_info("Thread " + std::to_string(thread_id) +
                         " - Message " + std::to_string(i));
            }
        };

        std::vector<std::thread> threads;
        auto start = std::chrono::high_resolution_clock::now();

        // 启动 10 个线程同时写日志
        for (int i = 0; i < 10; ++i)
        {
            threads.emplace_back(worker, i);
        }

        // 等待所有线程完成
        for (auto &t : threads)
        {
            t.join();
        }

        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

        std::cout << "10 threads logged 10,000 messages in " << duration.count() << " ms" << std::endl;

        shutdown_logger();
    }

    // 示例 5: 动态调整日志级别
    {
        std::cout << "\n=== Example 5: Dynamic Log Level ===" << std::endl;

        init_logger();

        log_debug("This won't show (default level is Info)");
        log_info("This will show");

        // 动态调整为 Debug 级别
        set_log_level(LogLevel::Debug);

        log_debug("Now debug messages will show");
        log_info("Info still shows");

        // 调整为 Error 级别
        set_log_level(LogLevel::Error);

        log_info("This won't show anymore");
        log_error("Only errors and above will show");

        shutdown_logger();
    }

    std::cout << "\n=== All examples completed ===" << std::endl;
    std::cout << "Check the logs/ directory for output files" << std::endl;

    return 0;
}
