#include "test_helpers.h"
#include <regex>

class LogFunctionsTest : public test_utils::LoggerTestFixture
{
};

TEST_F(LogFunctionsTest, LogTraceWritesToFile)
{
    auto config = make_config();
    mylib::init_logger(config);
    mylib::log_trace("trace msg");
    mylib::shutdown_logger();

    std::string content = read_log_file();
    EXPECT_NE(content.find("trace msg"), std::string::npos);
    EXPECT_NE(content.find("[trace]"), std::string::npos);
}

TEST_F(LogFunctionsTest, LogDebugWritesToFile)
{
    auto config = make_config();
    mylib::init_logger(config);
    mylib::log_debug("debug msg");
    mylib::shutdown_logger();

    std::string content = read_log_file();
    EXPECT_NE(content.find("debug msg"), std::string::npos);
    EXPECT_NE(content.find("[debug]"), std::string::npos);
}

TEST_F(LogFunctionsTest, LogInfoWritesToFile)
{
    auto config = make_config();
    mylib::init_logger(config);
    mylib::log_info("info msg");
    mylib::shutdown_logger();

    std::string content = read_log_file();
    EXPECT_NE(content.find("info msg"), std::string::npos);
    EXPECT_NE(content.find("[info]"), std::string::npos);
}

TEST_F(LogFunctionsTest, LogWarnWritesToFile)
{
    auto config = make_config();
    mylib::init_logger(config);
    mylib::log_warn("warn msg");
    mylib::shutdown_logger();

    std::string content = read_log_file();
    EXPECT_NE(content.find("warn msg"), std::string::npos);
    EXPECT_NE(content.find("[warning]"), std::string::npos);
}

TEST_F(LogFunctionsTest, LogErrorWritesToFile)
{
    auto config = make_config();
    mylib::init_logger(config);
    mylib::log_error("error msg");
    mylib::shutdown_logger();

    std::string content = read_log_file();
    EXPECT_NE(content.find("error msg"), std::string::npos);
    EXPECT_NE(content.find("[error]"), std::string::npos);
}

TEST_F(LogFunctionsTest, LogCriticalWritesToFile)
{
    auto config = make_config();
    mylib::init_logger(config);
    mylib::log_critical("critical msg");
    mylib::shutdown_logger();

    std::string content = read_log_file();
    EXPECT_NE(content.find("critical msg"), std::string::npos);
    EXPECT_NE(content.find("[critical]"), std::string::npos);
}

TEST_F(LogFunctionsTest, LogFormatIncludesTimestamp)
{
    auto config = make_config();
    mylib::init_logger(config);
    mylib::log_info("timestamp test");
    mylib::shutdown_logger();

    std::string content = read_log_file();
    // 匹配 [YYYY-MM-DD HH:MM:SS.uuuuuu] 格式（微秒精度）
    std::regex ts_pattern(R"(\[\d{4}-\d{2}-\d{2} \d{2}:\d{2}:\d{2}\.\d{6}\])");
    EXPECT_TRUE(std::regex_search(content, ts_pattern));
}

TEST_F(LogFunctionsTest, LogFormatIncludesThreadId)
{
    auto config = make_config();
    mylib::init_logger(config);
    mylib::log_info("thread id test");
    mylib::shutdown_logger();

    std::string content = read_log_file();
    // 匹配 [thread NNNNN] 格式
    std::regex thread_pattern(R"(\[thread \d+\])");
    EXPECT_TRUE(std::regex_search(content, thread_pattern));
}
