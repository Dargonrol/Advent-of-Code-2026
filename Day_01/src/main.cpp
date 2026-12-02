#include <vector>
#include <array>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <unordered_map>
#include <chrono>

#ifndef SOURCE_DIR
    #define SOURCE_DIR ""
#endif
#define BASE_PATH std::filesystem::path{SOURCE_DIR}

static int part_a();
static void part_b();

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

    int result;

    {
        std::cout << "Part A:" << std::endl;

        using clock = std::chrono::steady_clock;
        const auto start = clock::now();

        result = part_a();

        const auto end = clock::now();
        const auto elapsed_ns = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();

        std::cout << result;
        std::cout << " (time: " << elapsed_ns << "ns, " << elapsed_ns / 1e6 << "ms)" << std::endl;
    }


    //part_b();

    return 0;
}

int part_a()
{
    std::unordered_map<int, size_t> map;
    map.reserve(input.size());

    std::array<Entry, 3> topThree{{
            {.id = -1, .count = 0},
            {.id = -1, .count = 0},
            {.id = -1, .count = 0}
        }};

    for (const auto& val: input)
    {
        map[val] += 1;
    }

    const Entry& first = topThree[0];
    const Entry& second = topThree[1];
    const Entry& third = topThree[2];
    for (const auto& [key, val]: map)
    {
        size_t index = topThree.size();
        if (val > third.count)
            index--;
        else
            continue;

        if (val > second.count)
            index--;

        if (val > first.count)
            index--;

        if (index == 0)
        {
            std::swap(topThree[1], topThree[2]);
            std::swap(topThree[0], topThree[1]);
        } else if (index == 1)
        {
            std::swap(topThree[1], topThree[2]);
        }

        topThree[index] = {.id = key, .count = val};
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