#pragma once
#include <chrono>
#include <cmath>
#include <concepts>
#include <functional>
#include <numeric>
#include <optional>
#include <vector>
#include <algorithm>
#include <cstdint>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <type_traits>
#include <utility>
#include <sstream>
#include <string_view>
#include <string>

namespace Benchmark
{
    struct TimingStats
    {
        std::uint64_t min_ns{};
        std::uint64_t avg_ns{};
        std::uint64_t max_ns{};
    };

    template<class T>
    struct BenchmarkResult
    {
        TimingStats stats;
        std::optional<T> returnValue{};
    };

    template<>
    struct BenchmarkResult<void>
    {
        TimingStats stats;
        std::nullopt_t returnValue{std::nullopt};
    };
}

namespace
{
    constexpr std::string_view Reset = "\033[0m";
    constexpr std::string_view Bold  = "\033[1m";
    constexpr std::string_view Green = "\033[32m";
    constexpr std::string_view Cyan  = "\033[36m";
    constexpr std::string_view Red   = "\033[31m";
    constexpr std::string_view Gray  = "\033[90m";
    constexpr std::string_view White = "\033[37m";

    std::string FormatDuration(const std::uint64_t ns)
    {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(2);

        if (ns < 1'000ULL)
        {
            oss << ns << " ns";
        }
        else if (ns < 1'000'000ULL)
        {
            oss << (static_cast<double>(ns) / 1'000.0) << " us";
        }
        else if (ns < 1'000'000'000ULL)
        {
            oss << (static_cast<double>(ns) / 1'000'000.0) << " ms";
        }
        else
        {
            oss << (static_cast<double>(ns) / 1'000'000'000.0) << " s";
        }

        return oss.str();
    }

    template <class Func, class... Args>
    requires std::invocable<Func, Args...>
    auto InternalBenchmarkFunction(Func&& func, Args&&... args)
    {
        using ReturnT = std::invoke_result_t<Func, Args...>;

        const auto startTime = std::chrono::steady_clock::now();

        // void function
        if constexpr (std::is_void_v<ReturnT>)
        {
            std::invoke(std::forward<Func>(func), std::forward<Args>(args)...);

            const auto endTime = std::chrono::steady_clock::now();

            uint64_t time =  static_cast<std::uint64_t>(std::chrono::duration_cast<std::chrono::nanoseconds>(endTime - startTime).count());

            return Benchmark::BenchmarkResult<ReturnT>{
                .stats = {time, time, time}
            };
        } else
            // non void function
        {
            auto result = std::invoke(std::forward<Func>(func), std::forward<Args>(args)...);

            const auto endTime = std::chrono::steady_clock::now();

            uint64_t time = static_cast<std::uint64_t>(std::chrono::duration_cast<std::chrono::nanoseconds>(endTime - startTime).count());

            return Benchmark::BenchmarkResult<ReturnT>{
                .stats = {time, time, time},
                .returnValue = std::move(result)};
        }
    }
}

namespace Benchmark
{
    inline void PrintResult(const std::string_view label, const TimingStats& stats, const bool color = true)
    {
        auto c = [&](const std::string_view code) -> std::string_view {
            return color ? code : std::string_view{};
        };

#ifdef RELEASE_BUILD
        const char* const build_type = "RELEASE";
#elifdef DEBUG_BUILD
        const char* const build_type = "DEBUG";
#elifndef NDEBUG
        const char* const build_type = "DEBUG";
#else
        const char* const build_type = "UNKNOWN";
#endif


        std::cout
            << c(Bold) << std::left << std::setw(18) << label << c(Reset) << ' '
            << c(Gray) << "│ " << c(Reset) << ' '
            << c(Green) << "min " << std::right << std::setw(5) << FormatDuration(stats.min_ns) << c(Reset)
            << c(Gray) << "  │  " << c(Reset)
            << c(Cyan)  << "avg " << std::right << std::setw(5) << FormatDuration(stats.avg_ns) << c(Reset)
            << c(Gray) << "  │  " << c(Reset)
            << c(Red)   << "max " << std::right << std::setw(5) << FormatDuration(stats.max_ns) << c(Reset)
            << c(Gray) << "  │ " << c(Reset)
            << c(White) << "Build type: " << c(Bold) << build_type << c(Reset)
            << c(Gray) << " │ " << c(Reset)
            << '\n';
    }

    template <class Func, class... Args>
    requires std::invocable<Func, Args...>
    static auto BenchmarkFunction(const size_t iterations, Func&& func, Args&&... args)
    {
        using ReturnT = std::invoke_result_t<Func, Args...>;


        std::vector<uint64_t> accumulator;
        accumulator.reserve(iterations);
        BenchmarkResult<ReturnT> result;

        if (iterations == 0)
            return result;

        for (size_t i = 0; i < iterations; ++i)
        {
            result = InternalBenchmarkFunction(func, args...);
            accumulator.push_back(result.stats.avg_ns);
        }

        std::ranges::sort(accumulator);

        result.stats.max_ns = accumulator.back();
        result.stats.min_ns = accumulator.front();

        if (iterations > 3)
        {
            const auto upperTrim = static_cast<std::size_t>(std::floor(static_cast<double>(iterations) * 0.2));
            //const auto lowerTrim = 0;

            accumulator.erase(accumulator.begin(), accumulator.begin() + static_cast<std::ptrdiff_t>(upperTrim));
            //accumulator.erase(accumulator.end() - static_cast<std::ptrdiff_t>(lowerTrim), accumulator.end());
        }

        const uint64_t sum = std::accumulate(accumulator.begin(), accumulator.end(), uint64_t{0});

        result.stats.avg_ns = static_cast<uint64_t>(static_cast<double>(sum) / static_cast<double>(accumulator.size()));
        return result;
    }
}
