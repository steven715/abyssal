#include <gtest/gtest.h>
#include "logger.h"

// LoggerConfig 默认值测试

TEST(LoggerConfigTest, DefaultLogFilePath)
{
    abyssal::LoggerConfig config;
    EXPECT_EQ(config.log_file_path, "logs/app.log");
}

TEST(LoggerConfigTest, DefaultMaxFileSize)
{
    abyssal::LoggerConfig config;
    EXPECT_EQ(config.max_file_size, 10u * 1024 * 1024); // 10MB
}

TEST(LoggerConfigTest, DefaultMaxFiles)
{
    abyssal::LoggerConfig config;
    EXPECT_EQ(config.max_files, 5u);
}

TEST(LoggerConfigTest, DefaultLevel)
{
    abyssal::LoggerConfig config;
    EXPECT_EQ(config.level, abyssal::LogLevel::Info);
}

TEST(LoggerConfigTest, DefaultAsyncLogging)
{
    abyssal::LoggerConfig config;
    EXPECT_TRUE(config.async_logging);
}

TEST(LoggerConfigTest, DefaultAsyncQueueSize)
{
    abyssal::LoggerConfig config;
    EXPECT_EQ(config.async_queue_size, 8192u);
}

TEST(LoggerConfigTest, DefaultConsoleOutput)
{
    abyssal::LoggerConfig config;
    EXPECT_TRUE(config.console_output);
}

TEST(LoggerConfigTest, CustomValuesAreRetained)
{
    abyssal::LoggerConfig config;
    config.log_file_path = "/tmp/custom.log";
    config.max_file_size = 1024;
    config.max_files = 2;
    config.level = abyssal::LogLevel::Error;
    config.async_logging = false;
    config.async_queue_size = 4096;
    config.console_output = false;

    EXPECT_EQ(config.log_file_path, "/tmp/custom.log");
    EXPECT_EQ(config.max_file_size, 1024u);
    EXPECT_EQ(config.max_files, 2u);
    EXPECT_EQ(config.level, abyssal::LogLevel::Error);
    EXPECT_FALSE(config.async_logging);
    EXPECT_EQ(config.async_queue_size, 4096u);
    EXPECT_FALSE(config.console_output);
}
