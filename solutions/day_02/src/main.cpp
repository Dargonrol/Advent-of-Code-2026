#include <filesystem>
#include <iostream>
#include <chrono>
#include <cctype>
#include <string_view>
#include <vector>
#include <fstream>

#include "Input.h"
#include "../../../lib/benchmark/include/benchmark/Benchmark.h"

static std::vector<char> input;

static unsigned int partA();
static unsigned int partB();

int main()
{
    std::cout << "Advent of Code 2026 | Day 02" << std::endl;

    input = GetProcessedResource();

    {
        auto [stats, result] = Benchmark::BenchmarkFunction(10000, partA);
        Benchmark::PrintResult("Part A", stats);
        if (result)
            std::cout << "Part A results: " << *result << std::endl;
    }

    {
        auto [stats, result] = Benchmark::BenchmarkFunction(10000, partB);
        Benchmark::PrintResult("Part B", stats);
        if (result)
            std::cout << "Part B results: " << *result << std::endl;
    }

    return 0;
}

static inline int getCharPos(const unsigned char c)
{
    switch (c)
    {
    case 'r': return 0;
    case 'o': return 1;
    case 'y': return 2;
    case 'g': return 3;
    case 'b': return 4;
    case 'v': return 5;
    default: return 0;
    }
}

unsigned int partA()
{
    constexpr std::string_view PATTERN = "roygbv";

    constexpr unsigned int repeatLength = PATTERN.length();

    unsigned int result = 0;
    unsigned char currentPosChar = 'r';

    for (const auto& instructionChar: input)
    {
        unsigned int stepLength = 0;
        const unsigned int numericCurrentPosChar = getCharPos(currentPosChar);
        const unsigned int numericCurrentInstruction = getCharPos(instructionChar);

        const int tmp = static_cast<int>(numericCurrentPosChar) - static_cast<int>(numericCurrentInstruction);

        if (numericCurrentPosChar > numericCurrentInstruction)
        {
            stepLength = repeatLength - tmp;
            currentPosChar = instructionChar;
        }
        else if (currentPosChar == instructionChar)
        {
            stepLength = repeatLength;
        } else
        {
            stepLength = ~tmp + 1;
            currentPosChar = instructionChar;
        }

        result += stepLength;
    }

    return result;
}

unsigned int partB()
{
    constexpr std::string_view PATTERN = "roygbv";

    constexpr unsigned int repeatLength = PATTERN.length();

    unsigned int result = 0;
    unsigned char currentPosChar = 'r';

    std::vector<char> rearrangedInput(input);

    std::sort(rearrangedInput.begin(), rearrangedInput.end(), [](const char a, const char b)
    {
        const int scoreA = (a == 'r') ? 254 : getCharPos(a);
        const int scoreB = (b == 'r') ? 254 : getCharPos(b);

        return scoreA > scoreB;
    });

    for (const auto& instructionChar: rearrangedInput)
    {
        unsigned int stepLength = 0;
        const unsigned int numericCurrentPosChar = getCharPos(currentPosChar);
        const unsigned int numericCurrentInstruction = getCharPos(instructionChar);

        const int tmp = static_cast<int>(numericCurrentPosChar) - static_cast<int>(numericCurrentInstruction);

        if (numericCurrentPosChar > numericCurrentInstruction)
        {
            stepLength = repeatLength - tmp;
            currentPosChar = instructionChar;
        }
        else if (currentPosChar == instructionChar)
        {
            stepLength = repeatLength;
        } else
        {
            stepLength = ~tmp + 1;
            currentPosChar = instructionChar;
        }

        result += stepLength;
    }

    return result;
}