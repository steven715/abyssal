#include "test_helpers.h"

class FileRotationTest : public test_utils::LoggerTestFixture
{
};

TEST_F(FileRotationTest, RotatesWhenMaxSizeExceeded)
{
    auto config = make_config();
    config.max_file_size = 512; // 非常小的文件大小
    config.max_files = 3;
    mylib::init_logger(config);

    // 写入足够多的消息以触发轮转
    for (int i = 0; i < 100; ++i)
    {
        mylib::log_info("rotation test message number " + std::to_string(i) + " with some extra text to fill up space");
    }
    mylib::shutdown_logger();

    // 应该有多于 1 个日志文件
    EXPECT_GT(count_log_files("test"), 1u);
}

TEST_F(FileRotationTest, RespectsMaxFileCount)
{
    auto config = make_config();
    config.max_file_size = 256; // 非常小
    config.max_files = 3;
    mylib::init_logger(config);

    // 大量写入以触发多次轮转
    for (int i = 0; i < 200; ++i)
    {
        mylib::log_info("max files test message " + std::to_string(i) + " padding text here");
    }
    mylib::shutdown_logger();

    // 文件数不应超过 max_files + 1（当前活动文件 + 轮转文件）
    EXPECT_LE(count_log_files("test"), 4u); // 3 rotated + 1 active
}

TEST_F(FileRotationTest, RotatedFilesContainData)
{
    auto config = make_config();
    config.max_file_size = 512;
    config.max_files = 3;
    mylib::init_logger(config);

    for (int i = 0; i < 100; ++i)
    {
        mylib::log_info("data check msg " + std::to_string(i) + " extra padding text");
    }
    mylib::shutdown_logger();

    // 检查轮转文件非空
    for (const auto &entry : std::filesystem::directory_iterator(test_dir_))
    {
        EXPECT_GT(std::filesystem::file_size(entry.path()), 0u) << "File " << entry.path() << " is empty";
    }
}
