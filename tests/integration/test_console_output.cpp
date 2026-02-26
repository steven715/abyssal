#include "test_helpers.h"

class ConsoleOutputTest : public test_utils::LoggerTestFixture
{
};

TEST_F(ConsoleOutputTest, ConsoleEnabledWritesToStdout)
{
    auto config = make_config("test.log", /*async=*/false, /*console=*/true);
    mylib::init_logger(config);

    testing::internal::CaptureStdout();
    mylib::log_info("console test msg");
    mylib::shutdown_logger();

    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_NE(output.find("console test msg"), std::string::npos);
}

TEST_F(ConsoleOutputTest, ConsoleDisabledNoStdout)
{
    auto config = make_config("test.log", /*async=*/false, /*console=*/false);
    mylib::init_logger(config);

    testing::internal::CaptureStdout();
    mylib::log_info("silent msg");
    mylib::shutdown_logger();

    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_EQ(output.find("silent msg"), std::string::npos);

    // 但文件应该有记录
    std::string content = read_log_file();
    EXPECT_NE(content.find("silent msg"), std::string::npos);
}

TEST_F(ConsoleOutputTest, FileOutputWorksRegardlessOfConsole)
{
    // console=true 时文件输出也正常
    auto config = make_config("test.log", /*async=*/false, /*console=*/true);
    mylib::init_logger(config);
    mylib::log_info("both outputs msg");
    mylib::shutdown_logger();

    std::string content = read_log_file();
    EXPECT_NE(content.find("both outputs msg"), std::string::npos);
}
