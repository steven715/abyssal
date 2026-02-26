#pragma once
#include "logger.h"
#include <gtest/gtest.h>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>

namespace test_utils
{

    // 测试基类：处理 logger 生命周期和临时目录管理
    class LoggerTestFixture : public ::testing::Test
    {
      protected:
        std::filesystem::path test_dir_;

        void SetUp() override
        {
            // 为每个测试建立独立临时目录
            const auto *test_info = ::testing::UnitTest::GetInstance()->current_test_info();
            std::string dir_name = std::string(test_info->test_suite_name()) + "_" + std::string(test_info->name());

            test_dir_ = std::filesystem::temp_directory_path() / "abyssal_tests" / dir_name;
            std::filesystem::create_directories(test_dir_);
        }

        void TearDown() override
        {
            // 重置全局状态
            mylib::shutdown_logger();

            // 清理临时文件
            std::error_code ec;
            std::filesystem::remove_all(test_dir_, ec);
        }

        // 构建指向临时目录的测试配置
        mylib::LoggerConfig
        make_config(const std::string &filename = "test.log", bool async = false, bool console = false)
        {
            mylib::LoggerConfig config;
            config.log_file_path = (test_dir_ / filename).string();
            config.async_logging = async;
            config.console_output = console;
            config.level = mylib::LogLevel::Trace; // 测试中最宽松级别
            return config;
        }

        // 读取日志文件内容
        std::string read_log_file(const std::string &filename = "test.log")
        {
            std::ifstream ifs((test_dir_ / filename).string());
            std::stringstream ss;
            ss << ifs.rdbuf();
            return ss.str();
        }

        // 检查日志文件是否存在
        bool log_file_exists(const std::string &filename = "test.log")
        {
            return std::filesystem::exists(test_dir_ / filename);
        }

        // 统计测试目录中匹配的日志文件数
        size_t count_log_files(const std::string &stem = "test")
        {
            size_t count = 0;
            for (const auto &entry : std::filesystem::directory_iterator(test_dir_))
            {
                if (entry.path().filename().string().find(stem) != std::string::npos)
                {
                    ++count;
                }
            }
            return count;
        }
    };

} // namespace test_utils
