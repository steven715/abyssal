#include "test_helpers.h"
#include <thread>
#include <vector>

class MultithreadTest : public test_utils::LoggerTestFixture
{
};

TEST_F(MultithreadTest, ConcurrentSyncLoggingNoDataLoss)
{
    auto config = make_config("test.log", /*async=*/false);
    mylib::init_logger(config);

    const int num_threads = 10;
    const int msgs_per_thread = 100;
    std::vector<std::thread> threads;

    for (int t = 0; t < num_threads; ++t)
    {
        threads.emplace_back(
            [t, msgs_per_thread]()
            {
                for (int m = 0; m < msgs_per_thread; ++m)
                {
                    mylib::log_info("T" + std::to_string(t) + "_M" + std::to_string(m));
                }
            });
    }

    for (auto &th : threads)
    {
        th.join();
    }
    mylib::shutdown_logger();

    std::string content = read_log_file();

    // 验证每个线程的每条消息都存在
    for (int t = 0; t < num_threads; ++t)
    {
        for (int m = 0; m < msgs_per_thread; ++m)
        {
            std::string tag = "T" + std::to_string(t) + "_M" + std::to_string(m);
            EXPECT_NE(content.find(tag), std::string::npos) << "Missing message: " << tag;
        }
    }
}

TEST_F(MultithreadTest, ConcurrentAsyncLoggingNoDataLoss)
{
    auto config = make_config("test.log", /*async=*/true);
    mylib::init_logger(config);

    const int num_threads = 10;
    const int msgs_per_thread = 100;
    std::vector<std::thread> threads;

    for (int t = 0; t < num_threads; ++t)
    {
        threads.emplace_back(
            [t, msgs_per_thread]()
            {
                for (int m = 0; m < msgs_per_thread; ++m)
                {
                    mylib::log_info("AT" + std::to_string(t) + "_M" + std::to_string(m));
                }
            });
    }

    for (auto &th : threads)
    {
        th.join();
    }
    mylib::shutdown_logger();

    std::string content = read_log_file();

    for (int t = 0; t < num_threads; ++t)
    {
        for (int m = 0; m < msgs_per_thread; ++m)
        {
            std::string tag = "AT" + std::to_string(t) + "_M" + std::to_string(m);
            EXPECT_NE(content.find(tag), std::string::npos) << "Missing async message: " << tag;
        }
    }
}
