#include "test_helpers.h"

class AsyncLoggingTest : public test_utils::LoggerTestFixture
{
};

TEST_F(AsyncLoggingTest, AsyncModeLogsSuccessfully)
{
    auto config = make_config("test.log", /*async=*/true);
    mylib::init_logger(config);

    mylib::log_info("async test message");
    mylib::shutdown_logger(); // flush

    std::string content = read_log_file();
    EXPECT_NE(content.find("async test message"), std::string::npos);
}

TEST_F(AsyncLoggingTest, AsyncModeWritesAllMessages)
{
    auto config = make_config("test.log", /*async=*/true);
    mylib::init_logger(config);

    const int count = 1000;
    for (int i = 0; i < count; ++i)
    {
        mylib::log_info("async msg " + std::to_string(i));
    }
    mylib::shutdown_logger();

    std::string content = read_log_file();
    // 验证首尾消息都存在
    EXPECT_NE(content.find("async msg 0"), std::string::npos);
    EXPECT_NE(content.find("async msg 999"), std::string::npos);
}

TEST_F(AsyncLoggingTest, AsyncShutdownFlushesAll)
{
    auto config = make_config("test.log", /*async=*/true);
    mylib::init_logger(config);

    for (int i = 0; i < 500; ++i)
    {
        mylib::log_info("flush test " + std::to_string(i));
    }
    // 立即 shutdown — 应该 flush 所有待处理消息
    mylib::shutdown_logger();

    std::string content = read_log_file();
    EXPECT_NE(content.find("flush test 499"), std::string::npos);
}

TEST_F(AsyncLoggingTest, AsyncSmallQueueDoesNotLoseMessages)
{
    auto config = make_config("test.log", /*async=*/true);
    config.async_queue_size = 64; // 非常小的队列
    mylib::init_logger(config);

    const int count = 500;
    for (int i = 0; i < count; ++i)
    {
        mylib::log_info("small queue msg " + std::to_string(i));
    }
    mylib::shutdown_logger();

    std::string content = read_log_file();
    // blocking overflow 策略 — 不应丢失任何消息
    EXPECT_NE(content.find("small queue msg 0"), std::string::npos);
    EXPECT_NE(content.find("small queue msg 499"), std::string::npos);
}
