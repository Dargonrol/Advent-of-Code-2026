#include <iostream>
#include <string>
#include <vector>

#include "Input.h"
#include "benchmark/Benchmark.h"
#include "Barcode.h"

static std::vector<Barcode> inputPartA;
static std::vector<Barcode> inputPartB;

static unsigned int partA(const std::vector<Barcode>& input);

static int getNewIndex(int pattern_size, int old_index);

int main()
{
    std::cout << "Advent of Code 2026 | Day 04" << std::endl;

    inputPartA = GetProcessedInputPartA();
    inputPartB = GetProcessedInputPartB();

    {
        auto [stats, result] = Benchmark::BenchmarkFunction(1000, partA, inputPartA);
        Benchmark::PrintResult("Part A", stats);
        if (result) std::cout << "Result partA(): " << *result << std::endl;
    }

    {
        auto [stats, result] = Benchmark::BenchmarkFunction(5, partA, inputPartB);
        Benchmark::PrintResult("Part B", stats);
        if (result) std::cout << "Result partB(): " << *result << std::endl;
    }

    return 0;
}

int getNewIndex(const int pattern_size, const int old_index)
{
    const int tmp = old_index % pattern_size;

    return tmp == 0 ? pattern_size : tmp;
}

unsigned int partA(const std::vector<Barcode>& input)
{
    unsigned int minimumInstruction = 0;

    for (const auto& barcode: input)
    {
        if (barcode.code.size() == 1)
        {
            minimumInstruction += 1;
            continue;
        }
        if (barcode.numLetters == 1)
        {
            minimumInstruction += 1;
            continue;
        }

        if (barcode.numUniqueLetters == 1)
        {
            minimumInstruction += 1;
            continue;
        }

        // if 1 letter or less, always 1 istr

        // roygbv

        // o??v???y
        //
        // oXXvXXXy
        // 12341234
        //
        // oXyvX
        // OXyvXOXy
        // pos: 1, 4, 8
        // für jeden repeating größe indexes neu berechnen:
        // rep: 8 -> new pos: 1, 4, 8 | old pos: 1, 4, 8
        // rep: 7 -> new pos: 1, 4, 1 | old pos: 1, 4, 8
        // rep: 6 -> new pos: 1, 4, 2 | old pos: 1, 4, 8
        // rep: 5 -> new pos: 1, 4, 3 | old pos: 1, 4, 8
        // rep: 4 -> new pos: 1, 4, 4 | old pos: 1, 4, 8
        // rep: 3 -> new pos: 1, 1, 2 | old pos: 1, 4, 8
        // rep: 2 -> new pos: 1, 2, 2 | old pos: 1, 4, 8
        // rep: 1 -> new pos: 1, 1, 1 | old pos: 1, 4, 8
        //
        // Bei unterschiedlichen Buchstaben darf nicht der selbe index stehen. THIS IS THE SOLUTION!!!!
        // Wie rechen ich neue indices aus?
        // old_index % rep_length = ?
        // when ? == 0 then new_index should be rep_length
        // else new_index = ?
        //

        std::vector<int> newIndices;
        newIndices.reserve(8);

        for (int patternSize = 1; patternSize <= barcode.code.size(); ++patternSize)
        {
            newIndices.clear();
            const auto& oldIndices = barcode.indices;

            for (const int& oldIndex: oldIndices)
            {
                if (oldIndex == 0)
                    newIndices.push_back(0);
                else
                    newIndices.push_back(getNewIndex(patternSize, oldIndex));
            }

            // old indicies: 1 2 3 0 5 rgg?o
            // new indicies: 1 1 1 1 1 (example) patternSize = 1

            //

            bool patternValid = true;

            for (int currentArrayIndex = 0; currentArrayIndex < oldIndices.size(); ++currentArrayIndex)
            {
                for (int compareArrayIndex = currentArrayIndex + 1; compareArrayIndex < newIndices.size(); ++compareArrayIndex)
                {
                    if (newIndices[compareArrayIndex] == 0)
                        continue;

                    if (newIndices[compareArrayIndex] != newIndices[currentArrayIndex])
                        continue;

                    if (barcode.code[currentArrayIndex] != barcode.code[compareArrayIndex])
                        patternValid = false;
                }

                if (!patternValid)
                    break;
            }

            if (patternValid)
            {
                minimumInstruction += patternSize;
                break;
            }

        }
    }

    return minimumInstruction;
}
