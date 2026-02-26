#include <gtest/gtest.h>
#include "logger.h"

// LogLevel 枚举值测试

TEST(LogLevelTest, AllValuesAreDefined)
{
    // 确保所有枚举值都能编译和使用
    mylib::LogLevel trace = mylib::LogLevel::Trace;
    mylib::LogLevel debug = mylib::LogLevel::Debug;
    mylib::LogLevel info = mylib::LogLevel::Info;
    mylib::LogLevel warn = mylib::LogLevel::Warn;
    mylib::LogLevel error = mylib::LogLevel::Error;
    mylib::LogLevel critical = mylib::LogLevel::Critical;

    EXPECT_NE(static_cast<int>(trace), static_cast<int>(critical));
    (void)debug;
    (void)info;
    (void)warn;
    (void)error;
}

TEST(LogLevelTest, OrderingIsCorrect)
{
    // 验证级别顺序：Trace < Debug < Info < Warn < Error < Critical
    EXPECT_LT(static_cast<int>(mylib::LogLevel::Trace), static_cast<int>(mylib::LogLevel::Debug));
    EXPECT_LT(static_cast<int>(mylib::LogLevel::Debug), static_cast<int>(mylib::LogLevel::Info));
    EXPECT_LT(static_cast<int>(mylib::LogLevel::Info), static_cast<int>(mylib::LogLevel::Warn));
    EXPECT_LT(static_cast<int>(mylib::LogLevel::Warn), static_cast<int>(mylib::LogLevel::Error));
    EXPECT_LT(static_cast<int>(mylib::LogLevel::Error), static_cast<int>(mylib::LogLevel::Critical));
}

TEST(LogLevelTest, AllValuesAreDistinct)
{
    // 确保所有枚举值互不相同
    std::vector<int> values = {
        static_cast<int>(mylib::LogLevel::Trace),
        static_cast<int>(mylib::LogLevel::Debug),
        static_cast<int>(mylib::LogLevel::Info),
        static_cast<int>(mylib::LogLevel::Warn),
        static_cast<int>(mylib::LogLevel::Error),
        static_cast<int>(mylib::LogLevel::Critical),
    };

    for (size_t i = 0; i < values.size(); ++i)
    {
        for (size_t j = i + 1; j < values.size(); ++j)
        {
            EXPECT_NE(values[i], values[j]) << "LogLevel values at index " << i << " and " << j << " are equal";
        }
    }
}
