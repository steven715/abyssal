#include "logger.h"
#include <benchmark/benchmark.h>
#include <atomic>
#include <filesystem>
#include <string>

namespace
{
    // 为每个 benchmark 产生独立的日志路径，避免互相干扰
    std::string make_bench_log_path(const std::string &tag)
    {
        static std::atomic<uint64_t> counter{0};
        auto dir = std::filesystem::temp_directory_path() / "abyssal_bench";
        std::filesystem::create_directories(dir);
        return (dir / (tag + "_" + std::to_string(counter.fetch_add(1)) + ".log")).string();
    }

    abyssal::LoggerConfig bench_config(bool async, const std::string &tag)
    {
        abyssal::LoggerConfig cfg;
        cfg.log_file_path = make_bench_log_path(tag);
        cfg.async_logging = async;
        cfg.console_output = false;
        cfg.level = abyssal::LogLevel::Trace;
        cfg.async_queue_size = 8192;
        return cfg;
    }
}

// ─────────────────────────────────────────────────────────────────
// 单线程吞吐量：sync vs async
// ─────────────────────────────────────────────────────────────────
static void BM_LogInfo_Sync(benchmark::State &state)
{
    abyssal::shutdown_logger();
    abyssal::init_logger(bench_config(false, "sync"));

    for (auto _ : state)
    {
        abyssal::log_info("hello world");
    }
    state.SetItemsProcessed(state.iterations());

    abyssal::shutdown_logger();
}
BENCHMARK(BM_LogInfo_Sync);

static void BM_LogInfo_Async(benchmark::State &state)
{
    abyssal::shutdown_logger();
    abyssal::init_logger(bench_config(true, "async"));

    for (auto _ : state)
    {
        abyssal::log_info("hello world");
    }
    state.SetItemsProcessed(state.iterations());

    abyssal::shutdown_logger();
}
BENCHMARK(BM_LogInfo_Async);

// ─────────────────────────────────────────────────────────────────
// 等级过滤的开销（call site 调用了 log_info，但 level=Error 会过滤掉）
// ─────────────────────────────────────────────────────────────────
static void BM_LogInfo_Filtered(benchmark::State &state)
{
    abyssal::shutdown_logger();
    auto cfg = bench_config(false, "filtered");
    cfg.level = abyssal::LogLevel::Error; // 过滤掉所有 info
    abyssal::init_logger(cfg);

    for (auto _ : state)
    {
        abyssal::log_info("filtered out");
    }
    state.SetItemsProcessed(state.iterations());

    abyssal::shutdown_logger();
}
BENCHMARK(BM_LogInfo_Filtered);

// ─────────────────────────────────────────────────────────────────
// 格式化日志（fmt）的开销
// ─────────────────────────────────────────────────────────────────
static void BM_LogInfoFmt_Async(benchmark::State &state)
{
    abyssal::shutdown_logger();
    abyssal::init_logger(bench_config(true, "fmt"));

    int counter = 0;
    for (auto _ : state)
    {
        abyssal::log_info_fmt("user={} action={} value={}", "alice", "login", counter++);
    }
    state.SetItemsProcessed(state.iterations());

    abyssal::shutdown_logger();
}
BENCHMARK(BM_LogInfoFmt_Async);

// ─────────────────────────────────────────────────────────────────
// 多线程吞吐量：N 个线程同时写 async logger
// 测试 lock contention 与 queue 压力
// ─────────────────────────────────────────────────────────────────
static void BM_LogInfo_Async_MT(benchmark::State &state)
{
    if (state.thread_index() == 0)
    {
        abyssal::shutdown_logger();
        abyssal::init_logger(bench_config(true, "mt"));
    }

    for (auto _ : state)
    {
        abyssal::log_info("multithread message");
    }
    state.SetItemsProcessed(state.iterations());

    if (state.thread_index() == 0)
    {
        abyssal::shutdown_logger();
    }
}
BENCHMARK(BM_LogInfo_Async_MT)->ThreadRange(1, 8)->UseRealTime();
