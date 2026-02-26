#include "test_helpers.h"

class SyncLoggingTest : public test_utils::LoggerTestFixture
{
};

TEST_F(SyncLoggingTest, SyncModeWritesImmediately)
{
    auto config = make_config("test.log", /*async=*/false);
    mylib::init_logger(config);

    // 使用 error 级别（触发 flush_on(err) 自动刷新）
    mylib::log_error("sync immediate msg");

    // 同步模式 + error 级别自动刷新 — 不需要 shutdown 就能读取
    std::string content = read_log_file();
    EXPECT_NE(content.find("sync immediate msg"), std::string::npos);
}

TEST_F(SyncLoggingTest, SyncModeWritesAllMessages)
{
    auto config = make_config("test.log", /*async=*/false);
    mylib::init_logger(config);

    const int count = 1000;
    for (int i = 0; i < count; ++i)
    {
        mylib::log_info("sync msg " + std::to_string(i));
    }
    mylib::shutdown_logger();

    std::string content = read_log_file();
    EXPECT_NE(content.find("sync msg 0"), std::string::npos);
    EXPECT_NE(content.find("sync msg 999"), std::string::npos);
}
