#include "test_helpers.h"

class InitShutdownTest : public test_utils::LoggerTestFixture
{
};

TEST_F(InitShutdownTest, InitWithDefaultConfigDoesNotCrash)
{
    // 使用指向临时目录的配置，避免污染默认路径
    auto config = make_config();
    EXPECT_NO_THROW(abyssal::init_logger(config));
}

TEST_F(InitShutdownTest, InitCreatesLogDirectory)
{
    auto nested_dir = test_dir_ / "sub" / "dir";
    abyssal::LoggerConfig config;
    config.log_file_path = (nested_dir / "test.log").string();
    config.async_logging = false;
    config.console_output = false;
    config.level = abyssal::LogLevel::Trace;

    abyssal::init_logger(config);
    EXPECT_TRUE(std::filesystem::exists(nested_dir));
}

TEST_F(InitShutdownTest, InitCreatesLogFile)
{
    auto config = make_config();
    abyssal::init_logger(config);
    abyssal::log_info("create file test");
    abyssal::shutdown_logger();

    EXPECT_TRUE(log_file_exists());
}

TEST_F(InitShutdownTest, ShutdownResetsState)
{
    auto config = make_config();
    abyssal::init_logger(config);
    abyssal::shutdown_logger();

    // 重新初始化应该成功（不应报 "already initialized"）
    EXPECT_NO_THROW(abyssal::init_logger(config));
    abyssal::log_info("after reinit");
    abyssal::shutdown_logger();

    std::string content = read_log_file();
    EXPECT_NE(content.find("after reinit"), std::string::npos);
}

TEST_F(InitShutdownTest, ShutdownFlushesBufferedMessages)
{
    auto config = make_config();
    abyssal::init_logger(config);
    abyssal::log_info("buffered message");
    abyssal::shutdown_logger();

    std::string content = read_log_file();
    EXPECT_NE(content.find("buffered message"), std::string::npos);
}

TEST_F(InitShutdownTest, DoubleInitIgnored)
{
    auto config1 = make_config("first.log");
    auto config2 = make_config("second.log");

    abyssal::init_logger(config1);
    abyssal::init_logger(config2); // 应被忽略

    abyssal::log_info("goes to first");
    abyssal::shutdown_logger();

    // 消息应写入 first.log，不是 second.log
    EXPECT_TRUE(log_file_exists("first.log"));
    std::string content = read_log_file("first.log");
    EXPECT_NE(content.find("goes to first"), std::string::npos);
}

TEST_F(InitShutdownTest, ShutdownWithoutInitIsNoOp)
{
    EXPECT_NO_THROW(abyssal::shutdown_logger());
}

TEST_F(InitShutdownTest, MultipleShutdownsAreIdempotent)
{
    auto config = make_config();
    abyssal::init_logger(config);
    EXPECT_NO_THROW(abyssal::shutdown_logger());
    EXPECT_NO_THROW(abyssal::shutdown_logger());
    EXPECT_NO_THROW(abyssal::shutdown_logger());
}

TEST_F(InitShutdownTest, AutoInitOnFirstLog)
{
    // 不调用 init_logger，直接 log — ensure_initialized() 应自动初始化
    abyssal::log_info("auto init test");
    abyssal::shutdown_logger();

    EXPECT_TRUE(std::filesystem::exists("logs/app.log"));
    std::filesystem::remove_all("logs");
}

TEST_F(InitShutdownTest, SetLogLevelWithoutInitDoesNotCrash)
{
    EXPECT_NO_THROW(abyssal::set_log_level(abyssal::LogLevel::Debug));
}

TEST_F(InitShutdownTest, AllLogFunctionsCallable)
{
    // smoke test：6 个等级函数都能呼叫且不 crash
    auto config = make_config();
    abyssal::init_logger(config);

    EXPECT_NO_THROW(abyssal::log_trace("t"));
    EXPECT_NO_THROW(abyssal::log_debug("d"));
    EXPECT_NO_THROW(abyssal::log_info("i"));
    EXPECT_NO_THROW(abyssal::log_warn("w"));
    EXPECT_NO_THROW(abyssal::log_error("e"));
    EXPECT_NO_THROW(abyssal::log_critical("c"));

    EXPECT_NO_THROW(abyssal::log_info_fmt("info {}", 1));
    EXPECT_NO_THROW(abyssal::log_warn_fmt("warn {}", 2));
    EXPECT_NO_THROW(abyssal::log_error_fmt("err {}", 3));
    EXPECT_NO_THROW(abyssal::log_debug_fmt("dbg {}", 4));
}
