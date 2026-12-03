#include <benchmark/Benchmark.h>
#include "FileLoader.h"

static InputData inputData;

static unsigned int partA();
static unsigned int partB();

int main()
{
    inputData = FileLoader::GetResource();

    {
        auto [stats, result] = Benchmark::BenchmarkFunction(100, partA);
        Benchmark::PrintResult("Part A", stats);
        if (result) std::cout << "Result partA(): " << *result << std::endl;
    }

    {
        auto [stats, result] = Benchmark::BenchmarkFunction(100, partB);
        Benchmark::PrintResult("Part B", stats);
        if (result) std::cout << "Result partA(): " << *result << std::endl;
    }
}

unsigned int partA()
{
    return 0;
}

unsigned int partB()
{
    return 0;
}
