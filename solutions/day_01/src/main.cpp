#include <vector>
#include <array>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <chrono>
#include <benchmark/Benchmark.h>

#ifndef SOURCE_DIR
    #define SOURCE_DIR ""
#endif
#define BASE_PATH std::filesystem::path{SOURCE_DIR}

static int part_a();
static int part_b();

static void LoadResources();

static std::vector<int> input;


struct Entry
{
    int id = -1;
    size_t count = 0;

    bool operator==(const Entry&) const = default;

    std::strong_ordering operator<=>(const Entry& other) const
    {
        if (count == other.count)
            return id <=> other.id;
        return count <=> other.count;
    }

    friend std::ostream& operator<<(std::ostream& os, const Entry& entry)
    {
        return os << "ID: " << entry.id << " Count: " << entry.count;
    }
};

int main()
{
    std::cout << "Advent of Code 2026 | Day 01" << std::endl;

    LoadResources();

    {
        auto [stats, result] = Benchmark::BenchmarkFunction(10000, part_a);
        Benchmark::PrintResult("Part A", stats);
        if (result)
            std::cout << "Part A results: " << *result << std::endl;
    }

    {
        auto [stats, result] = Benchmark::BenchmarkFunction(10000, part_b);
        Benchmark::PrintResult("Part B", stats);
        if (result)
            std::cout << "Part B results: " << *result << std::endl;
    }

    return 0;
}

int part_a()
{
    std::vector<int> count_vector(1000, 0);

    std::array<Entry, 3> topThree{{
            {.id = -1, .count = 0},
            {.id = -1, .count = 0},
            {.id = -1, .count = 0}
        }};

    for (const auto& id: input)
    {
        count_vector[id] += 1;
    }

    const Entry& first = topThree[0];
    const Entry& second = topThree[1];
    const Entry& third = topThree[2];
    for (size_t id = 0; id < count_vector.size(); ++id)
    {
        const int count = count_vector[id];
        size_t index = topThree.size();
        if (count > third.count)
            index--;
        else
            continue;

        if (count > second.count)
            index--;

        if (count > first.count)
            index--;

        if (index == 0)
        {
            std::swap(topThree[1], topThree[2]);
            std::swap(topThree[0], topThree[1]);
        } else if (index == 1)
        {
            std::swap(topThree[1], topThree[2]);
        }

        topThree[index] = {.id = static_cast<int>(id), .count = static_cast<size_t>(count)};
    }

    return first.id * second.id * third.id;
}

int part_b()
{
    std::vector<int> count_vector(1000, 0);

    std::array<Entry, 3> topThree{{
        {.id = -1, .count = std::numeric_limits<int>::max()},
        {.id = -1, .count = std::numeric_limits<int>::max()},
        {.id = -1, .count = std::numeric_limits<int>::max()}
    }};

    for (const auto& id: input)
    {
        count_vector[id] += 1;
    }

    const Entry& first = topThree[0];
    const Entry& second = topThree[1];
    const Entry& third = topThree[2];
    for (size_t id = 0; id < count_vector.size(); ++id)
    {
        const int count = count_vector[id];

        if (count == 0)
            continue;

        size_t index = topThree.size();
        if (count < third.count)
            index--;
        else
            continue;

        if (count < second.count)
            index--;

        if (count < first.count)
            index--;

        if (index == 0)
        {
            std::swap(topThree[1], topThree[2]);
            std::swap(topThree[0], topThree[1]);
        } else if (index == 1)
        {
            std::swap(topThree[1], topThree[2]);
        }

        topThree[index] = {.id = static_cast<int>(id), .count = static_cast<size_t>(count)};
    }

    return first.id * second.id * third.id;
}

void LoadResources()
{
    namespace fs = std::filesystem;

    const fs::path path{BASE_PATH / "res/input"};

    std::ifstream file(path, std::ios::binary);

    if (!file)
    {
        std::cerr << "Failed to open file: " << path.c_str() << std::endl;;
        return;
    }

    int num = 0;

    while (file >> num)
    {
        input.push_back(num);
    }

    if (file.bad())
    {
        std::cerr << "Error while reading file" << path << std::endl;
    }
}