#include "test_helpers.h"

class LogLevelControlTest : public test_utils::LoggerTestFixture
{
};

TEST_F(LogLevelControlTest, InfoLevelFiltersTrace)
{
    auto config = make_config();
    config.level = mylib::LogLevel::Info;
    mylib::init_logger(config);

    mylib::log_trace("hidden trace");
    mylib::log_info("visible info");
    mylib::shutdown_logger();

    std::string content = read_log_file();
    EXPECT_EQ(content.find("hidden trace"), std::string::npos);
    EXPECT_NE(content.find("visible info"), std::string::npos);
}

TEST_F(LogLevelControlTest, InfoLevelFiltersDebug)
{
    auto config = make_config();
    config.level = mylib::LogLevel::Info;
    mylib::init_logger(config);

    mylib::log_debug("hidden debug");
    mylib::log_info("visible info");
    mylib::shutdown_logger();

    std::string content = read_log_file();
    EXPECT_EQ(content.find("hidden debug"), std::string::npos);
    EXPECT_NE(content.find("visible info"), std::string::npos);
}

TEST_F(LogLevelControlTest, DebugLevelAllowsDebugAndAbove)
{
    auto config = make_config();
    config.level = mylib::LogLevel::Debug;
    mylib::init_logger(config);

    mylib::log_trace("hidden trace");
    mylib::log_debug("visible debug");
    mylib::log_info("visible info");
    mylib::shutdown_logger();

    std::string content = read_log_file();
    EXPECT_EQ(content.find("hidden trace"), std::string::npos);
    EXPECT_NE(content.find("visible debug"), std::string::npos);
    EXPECT_NE(content.find("visible info"), std::string::npos);
}

TEST_F(LogLevelControlTest, ErrorLevelOnlyAllowsErrorAndCritical)
{
    auto config = make_config();
    config.level = mylib::LogLevel::Error;
    mylib::init_logger(config);

    mylib::log_info("hidden info");
    mylib::log_warn("hidden warn");
    mylib::log_error("visible error");
    mylib::log_critical("visible critical");
    mylib::shutdown_logger();

    std::string content = read_log_file();
    EXPECT_EQ(content.find("hidden info"), std::string::npos);
    EXPECT_EQ(content.find("hidden warn"), std::string::npos);
    EXPECT_NE(content.find("visible error"), std::string::npos);
    EXPECT_NE(content.find("visible critical"), std::string::npos);
}

TEST_F(LogLevelControlTest, SetLogLevelDynamicChange)
{
    auto config = make_config();
    config.level = mylib::LogLevel::Info;
    mylib::init_logger(config);

    mylib::log_debug("before change - hidden");
    mylib::set_log_level(mylib::LogLevel::Debug);
    mylib::log_debug("after change - visible");
    mylib::shutdown_logger();

    std::string content = read_log_file();
    EXPECT_EQ(content.find("before change - hidden"), std::string::npos);
    EXPECT_NE(content.find("after change - visible"), std::string::npos);
}

TEST_F(LogLevelControlTest, SetLogLevelBeforeInitDoesNotCrash)
{
    // 未初始化时调用 set_log_level 应安全（输出 stderr 警告）
    EXPECT_NO_THROW(mylib::set_log_level(mylib::LogLevel::Debug));
}
