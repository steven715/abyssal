#include "test_helpers.h"

class EdgeCaseTest : public test_utils::LoggerTestFixture
{
};

TEST_F(EdgeCaseTest, ShutdownWithoutInitIsNoOp)
{
    EXPECT_NO_THROW(mylib::shutdown_logger());
}

TEST_F(EdgeCaseTest, MultipleShutdownsAreIdempotent)
{
    auto config = make_config();
    mylib::init_logger(config);
    EXPECT_NO_THROW(mylib::shutdown_logger());
    EXPECT_NO_THROW(mylib::shutdown_logger());
    EXPECT_NO_THROW(mylib::shutdown_logger());
}

TEST_F(EdgeCaseTest, InitAfterShutdownWorks)
{
    auto config1 = make_config("first.log");
    mylib::init_logger(config1);
    mylib::log_info("first run");
    mylib::shutdown_logger();

    auto config2 = make_config("second.log");
    mylib::init_logger(config2);
    mylib::log_info("second run");
    mylib::shutdown_logger();

    std::string content2 = read_log_file("second.log");
    EXPECT_NE(content2.find("second run"), std::string::npos);
}

TEST_F(EdgeCaseTest, AutoInitOnFirstLog)
{
    // 不调用 init_logger，直接 log — ensure_initialized() 应自动初始化
    // 使用默认配置（logs/app.log）
    mylib::log_info("auto init test");
    mylib::shutdown_logger();

    // 默认路径 logs/app.log 应该存在
    EXPECT_TRUE(std::filesystem::exists("logs/app.log"));

    // 清理默认路径文件
    std::filesystem::remove_all("logs");
}

TEST_F(EdgeCaseTest, EmptyStringMessage)
{
    auto config = make_config();
    mylib::init_logger(config);
    EXPECT_NO_THROW(mylib::log_info(""));
    mylib::shutdown_logger();
}

TEST_F(EdgeCaseTest, VeryLongMessage)
{
    auto config = make_config();
    mylib::init_logger(config);

    std::string long_msg(100000, 'A');
    EXPECT_NO_THROW(mylib::log_info(long_msg));
    mylib::shutdown_logger();

    std::string content = read_log_file();
    // 验证超长消息确实被写入
    EXPECT_NE(content.find(std::string(100, 'A')), std::string::npos);
}

TEST_F(EdgeCaseTest, SpecialCharactersInMessage)
{
    auto config = make_config();
    mylib::init_logger(config);

    EXPECT_NO_THROW(mylib::log_info("newline\nand\ttab"));
    EXPECT_NO_THROW(mylib::log_info("unicode: \xC3\xA9\xC3\xA0\xC3\xBC")); // éàü
    EXPECT_NO_THROW(mylib::log_info("brackets: {key: \"value\"}"));
    mylib::shutdown_logger();
}

TEST_F(EdgeCaseTest, RapidLogCalls)
{
    auto config = make_config();
    mylib::init_logger(config);

    // 快速连续调用不应崩溃
    for (int i = 0; i < 10000; ++i)
    {
        mylib::log_info("rapid " + std::to_string(i));
    }
    mylib::shutdown_logger();

    std::string content = read_log_file();
    EXPECT_NE(content.find("rapid 0"), std::string::npos);
    EXPECT_NE(content.find("rapid 9999"), std::string::npos);
}

TEST_F(EdgeCaseTest, SetLogLevelWithoutInit)
{
    // 未初始化时调用 set_log_level — 不应崩溃
    EXPECT_NO_THROW(mylib::set_log_level(mylib::LogLevel::Debug));
}

TEST_F(EdgeCaseTest, DoubleInitIgnoresSecondCall)
{
    auto config1 = make_config("first.log");
    auto config2 = make_config("second.log");

    mylib::init_logger(config1);
    mylib::init_logger(config2); // 应被忽略

    mylib::log_info("which file?");
    mylib::shutdown_logger();

    // 应该写入第一个文件
    std::string content1 = read_log_file("first.log");
    EXPECT_NE(content1.find("which file?"), std::string::npos);
}
