#include <benchmark/Benchmark.h>
#include "FileLoader.h"

static InputData inputData;

static unsigned int partA();
static unsigned int partB();

int main()
{
    inputData = FileLoader::GetResource();

    {
        auto [stats, result] = Benchmark::BenchmarkFunction(10000, partA);
        Benchmark::PrintResult("Part A", stats);
        if (result) std::cout << "Result partA(): " << *result << std::endl;
    }

    {
        auto [stats, result] = Benchmark::BenchmarkFunction(100, partB);
        Benchmark::PrintResult("Part B", stats);
        if (result) std::cout << "Result partB(): " << *result << std::endl;
    }
}

unsigned int partA()
{
    const int rowLength = static_cast<int>(inputData.rowLength);
    const int dataSize = static_cast<int>(inputData.data.size());

    const auto& data = inputData.data;

    unsigned int result = 0;

    if (rowLength <= 1 || dataSize <= rowLength)
        return 0;

    for (int i = 0; i < dataSize - rowLength; ++i)
    {
        if (data[i] != Field::TREE)
            continue;

        if ((i + 1) % rowLength == 0)
            continue;

        const int currentColum = i % rowLength;

        const int maxSquareSize = rowLength - currentColum - 1;
        for (int currentSquareSize = 1; currentSquareSize <= maxSquareSize; ++currentSquareSize)
        {
            if (
                static_cast<size_t>(i + rowLength * currentSquareSize + currentSquareSize) < data.size() &&
                data[i + currentSquareSize] == Field::TREE &&
                data[i + rowLength * currentSquareSize] == Field::TREE &&
                data[i + rowLength * currentSquareSize + currentSquareSize] == Field::TREE
                )
            {
                ++result;
            }
        }
    }

    return result;
}

unsigned int partB()
{
    return 0;
}
