#include <iostream>
#include <string>
#include <vector>

#include "Input.h"
#include "benchmark/Benchmark.h"

static std::vector<std::string> inputData;

static unsigned int partA();
static unsigned int partB();

int main()
{
    std::cout << "Advent of Code 2026 | Day 03" << std::endl;

    inputData = GetProcessedInput();

    {
        auto [stats, result] = Benchmark::BenchmarkFunction(10000, partA);
        Benchmark::PrintResult("Part A", stats);
        if (result) std::cout << "Result partA(): " << *result << std::endl;
    }

    {
        auto [stats, result] = Benchmark::BenchmarkFunction(1000, partB);
        Benchmark::PrintResult("Part B", stats);
        if (result) std::cout << "Result partB(): " << *result << std::endl;
    }

    return 0;
}

unsigned int partA()
{

}

unsigned int partB()
{

}
