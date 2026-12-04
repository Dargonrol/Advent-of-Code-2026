#include <benchmark/Benchmark.h>
#include "FileLoader.h"

static InputData inputData;

static unsigned int partA();
static unsigned int partB();

int main()
{
    std::cout << "Advent of Code 2026 | Day 03" << std::endl;

    inputData = FileLoader::GetResource();

    {
        auto [stats, result] = Benchmark::BenchmarkFunction(10000, partA);
        Benchmark::PrintResult("Part A", stats);
        if (result) std::cout << "Result partA(): " << *result << std::endl;
    } // 394 is correct

    {
        auto [stats, result] = Benchmark::BenchmarkFunction(1000, partB);
        Benchmark::PrintResult("Part B", stats);
        if (result) std::cout << "Result partB(): " << *result << std::endl;
    } // 1968 is correct
}

unsigned int partA()
{
    const int rowLength = static_cast<int>(inputData.rowLength);
    const int dataSize = static_cast<int>(inputData.data.size());
    const int columLength = dataSize / rowLength;

    const auto& data = inputData.data;

    unsigned int result = 0;

    if (rowLength <= 1 || dataSize <= rowLength)
        return 0;

    for (int y = 0; y < columLength - 1; ++y)
    {
        for (int x = 0; x < rowLength - 1; ++x)
        {
            const int currentIndex = rowLength * y + x;

            if (data[currentIndex] != Field::TREE)
                continue;

            const int maxSquareLength = rowLength - x;
            for (int currentSquareLength = 1; currentSquareLength < maxSquareLength; ++currentSquareLength)
            {
                const int topRightCorner = currentIndex + currentSquareLength;
                const int bottomLeftCorner = currentIndex + rowLength * currentSquareLength;
                const int bottomRightCorner = bottomLeftCorner + currentSquareLength;

                if (static_cast<size_t>(bottomRightCorner) >= data.size())
                    break;

                if (
                    data[bottomRightCorner] == Field::TREE &&
                    data[bottomLeftCorner] == Field::TREE &&
                    data[topRightCorner] == Field::TREE)
                {
                    ++result;
                }
            }
        }
    }

    return result;
}

unsigned int partB()
{
    const int rowLength = static_cast<int>(inputData.rowLength);
    const int dataSize = static_cast<int>(inputData.data.size());
    const int columLength = dataSize / rowLength;

    const auto& data = inputData.data;

    unsigned int result = 0;

    if (rowLength <= 1 || dataSize <= rowLength)
        return 0;

    for (int y = 0; y < columLength - 1; ++y)
    {
        for (int x = 0; x < rowLength; ++x)
        {
            const int currentIndex = rowLength * y + x;

            if (data[currentIndex] != Field::TREE)
                continue;

            const int maxSquareLength = rowLength - x;
            for (int currentTestX = 1; currentTestX < maxSquareLength; ++currentTestX)
            {
                for (int currentTestY = y; currentTestY < columLength; ++currentTestY)
                {
                    const int deviation = currentTestY - y;

                    const int topRightCornerX = x + currentTestX;
                    const int topRightCornerY = y + deviation;
                    const int topRightCornerIndex = topRightCornerX + rowLength * topRightCornerY;

                    const int bottomLeftCornerX = x - deviation;
                    const int bottomLeftCornerY = y + currentTestX;
                    const int bottomLeftCornerIndex = bottomLeftCornerX + bottomLeftCornerY * rowLength;

                    const int bottomRightCornerX = x + currentTestX - deviation;
                    const int bottomRightCornerY = y + currentTestX + deviation;
                    const int bottomRightCornerIndex = bottomRightCornerX + bottomRightCornerY* rowLength;

                    if (
                        !((topRightCornerX < rowLength && topRightCornerY < columLength) &&
                        bottomLeftCornerX >= 0 && bottomLeftCornerY < columLength &&
                        bottomRightCornerX < rowLength && bottomRightCornerX >= 0 && bottomRightCornerY < columLength))
                    {
                        break;
                    }

                    if (
                        data[bottomRightCornerIndex] == Field::TREE &&
                        data[bottomLeftCornerIndex] == Field::TREE &&
                        data[topRightCornerIndex] == Field::TREE)
                    {
                        ++result;
                    }
                }
            }
        }
    }

    return result;
}
