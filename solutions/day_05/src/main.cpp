#include <iostream>
#include <unordered_set>
#include <vector>

#include "Input.h"
#include "benchmark/Benchmark.h"

static std::vector<Action> input;

static unsigned int partA();

static int getNewIndex(int pattern_size, int old_index);

int main()
{
    std::cout << "Advent of Code 2026 | Day 05" << std::endl;

    input = GetProcessedInputs();

    {
        auto [stats, result] = Benchmark::BenchmarkFunction(1000, partA);
        Benchmark::PrintResult("Part A", stats);
        if (result) std::cout << "Result partA(): " << *result << std::endl;
    }

    if (false) {
        auto [stats, result] = Benchmark::BenchmarkFunction(5, partA);
        Benchmark::PrintResult("Part B", stats);
        if (result) std::cout << "Result partB(): " << *result << std::endl;
    }

    return 0;
}

unsigned int partA()
{
    std::unordered_set<int> numbers;
    for (const auto& actionA: input)
    {
        for (const auto& actionB: input)
        {
            for (const auto& actionC: input)
            {
                int number = 0;
                actionA.ApplyOperationOnNumber(number);
                actionB.ApplyOperationOnNumber(number);
                actionC.ApplyOperationOnNumber(number);
                numbers.insert(number);
            }
        }
    }

    return std::accumulate(numbers.begin(), numbers.end(), int{0});
}
