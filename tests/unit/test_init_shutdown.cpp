#include "test_helpers.h"

class InitShutdownTest : public test_utils::LoggerTestFixture
{
};

TEST_F(InitShutdownTest, InitWithDefaultConfigDoesNotCrash)
{
    // 使用指向临时目录的配置，避免污染默认路径
    auto config = make_config();
    EXPECT_NO_THROW(mylib::init_logger(config));
}

TEST_F(InitShutdownTest, InitCreatesLogDirectory)
{
    auto nested_dir = test_dir_ / "sub" / "dir";
    mylib::LoggerConfig config;
    config.log_file_path = (nested_dir / "test.log").string();
    config.async_logging = false;
    config.console_output = false;
    config.level = mylib::LogLevel::Trace;

    mylib::init_logger(config);
    EXPECT_TRUE(std::filesystem::exists(nested_dir));
}

TEST_F(InitShutdownTest, InitCreatesLogFile)
{
    auto config = make_config();
    mylib::init_logger(config);
    mylib::log_info("create file test");
    mylib::shutdown_logger();

    EXPECT_TRUE(log_file_exists());
}

TEST_F(InitShutdownTest, ShutdownResetsState)
{
    auto config = make_config();
    mylib::init_logger(config);
    mylib::shutdown_logger();

    // 重新初始化应该成功（不应报 "already initialized"）
    EXPECT_NO_THROW(mylib::init_logger(config));
    mylib::log_info("after reinit");
    mylib::shutdown_logger();

    std::string content = read_log_file();
    EXPECT_NE(content.find("after reinit"), std::string::npos);
}

TEST_F(InitShutdownTest, ShutdownFlushesBufferedMessages)
{
    auto config = make_config();
    mylib::init_logger(config);
    mylib::log_info("buffered message");
    mylib::shutdown_logger();

    std::string content = read_log_file();
    EXPECT_NE(content.find("buffered message"), std::string::npos);
}

TEST_F(InitShutdownTest, DoubleInitIgnored)
{
    auto config1 = make_config("first.log");
    auto config2 = make_config("second.log");

    mylib::init_logger(config1);
    mylib::init_logger(config2); // 应被忽略

    mylib::log_info("goes to first");
    mylib::shutdown_logger();

    // 消息应写入 first.log，不是 second.log
    EXPECT_TRUE(log_file_exists("first.log"));
    std::string content = read_log_file("first.log");
    EXPECT_NE(content.find("goes to first"), std::string::npos);
}

TEST_F(InitShutdownTest, ShutdownWithoutInitIsNoOp)
{
    EXPECT_NO_THROW(mylib::shutdown_logger());
}
