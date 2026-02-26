#include "test_helpers.h"

class LogFmtTest : public test_utils::LoggerTestFixture
{
};

TEST_F(LogFmtTest, LogInfoFmtFormatsMessage)
{
    auto config = make_config();
    mylib::init_logger(config);
    mylib::log_info_fmt("Hello {}", "world");
    mylib::shutdown_logger();

    std::string content = read_log_file();
    EXPECT_NE(content.find("Hello world"), std::string::npos);
}

TEST_F(LogFmtTest, LogErrorFmtFormatsMessage)
{
    auto config = make_config();
    mylib::init_logger(config);
    mylib::log_error_fmt("Error code: {}", 42);
    mylib::shutdown_logger();

    std::string content = read_log_file();
    EXPECT_NE(content.find("Error code: 42"), std::string::npos);
    EXPECT_NE(content.find("[error]"), std::string::npos);
}

TEST_F(LogFmtTest, LogWarnFmtFormatsMessage)
{
    auto config = make_config();
    mylib::init_logger(config);
    mylib::log_warn_fmt("Disk usage: {}%", 95);
    mylib::shutdown_logger();

    std::string content = read_log_file();
    EXPECT_NE(content.find("Disk usage: 95%"), std::string::npos);
    EXPECT_NE(content.find("[warning]"), std::string::npos);
}

TEST_F(LogFmtTest, LogDebugFmtFormatsMessage)
{
    auto config = make_config();
    mylib::init_logger(config);
    mylib::log_debug_fmt("Query took {} ms", 123);
    mylib::shutdown_logger();

    std::string content = read_log_file();
    EXPECT_NE(content.find("Query took 123 ms"), std::string::npos);
}

TEST_F(LogFmtTest, LogInfoFmtMultipleArgs)
{
    auto config = make_config();
    mylib::init_logger(config);
    mylib::log_info_fmt("User {} performed action {}", "alice", "login");
    mylib::shutdown_logger();

    std::string content = read_log_file();
    EXPECT_NE(content.find("User alice performed action login"), std::string::npos);
}
