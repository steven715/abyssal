#include <gtest/gtest.h>
#include "logger.h"

// LogLevel 枚举值测试

TEST(LogLevelTest, AllValuesAreDefined)
{
    // 确保所有枚举值都能编译和使用
    abyssal::LogLevel trace = abyssal::LogLevel::Trace;
    abyssal::LogLevel debug = abyssal::LogLevel::Debug;
    abyssal::LogLevel info = abyssal::LogLevel::Info;
    abyssal::LogLevel warn = abyssal::LogLevel::Warn;
    abyssal::LogLevel error = abyssal::LogLevel::Error;
    abyssal::LogLevel critical = abyssal::LogLevel::Critical;

    EXPECT_NE(static_cast<int>(trace), static_cast<int>(critical));
    (void)debug;
    (void)info;
    (void)warn;
    (void)error;
}

TEST(LogLevelTest, OrderingIsCorrect)
{
    // 验证级别顺序：Trace < Debug < Info < Warn < Error < Critical
    EXPECT_LT(static_cast<int>(abyssal::LogLevel::Trace), static_cast<int>(abyssal::LogLevel::Debug));
    EXPECT_LT(static_cast<int>(abyssal::LogLevel::Debug), static_cast<int>(abyssal::LogLevel::Info));
    EXPECT_LT(static_cast<int>(abyssal::LogLevel::Info), static_cast<int>(abyssal::LogLevel::Warn));
    EXPECT_LT(static_cast<int>(abyssal::LogLevel::Warn), static_cast<int>(abyssal::LogLevel::Error));
    EXPECT_LT(static_cast<int>(abyssal::LogLevel::Error), static_cast<int>(abyssal::LogLevel::Critical));
}

TEST(LogLevelTest, AllValuesAreDistinct)
{
    // 确保所有枚举值互不相同
    std::vector<int> values = {
        static_cast<int>(abyssal::LogLevel::Trace),
        static_cast<int>(abyssal::LogLevel::Debug),
        static_cast<int>(abyssal::LogLevel::Info),
        static_cast<int>(abyssal::LogLevel::Warn),
        static_cast<int>(abyssal::LogLevel::Error),
        static_cast<int>(abyssal::LogLevel::Critical),
    };

    for (size_t i = 0; i < values.size(); ++i)
    {
        for (size_t j = i + 1; j < values.size(); ++j)
        {
            EXPECT_NE(values[i], values[j]) << "LogLevel values at index " << i << " and " << j << " are equal";
        }
    }
}
