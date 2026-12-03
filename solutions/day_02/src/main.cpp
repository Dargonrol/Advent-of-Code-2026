#include <filesystem>
#include <iostream>
#include <chrono>
#include <cctype>
#include <string_view>
#include <vector>
#include <fstream>

#ifndef SOURCE_DIR
    #define SOURCE_DIR ""
#endif
#define BASE_PATH std::filesystem::path{SOURCE_DIR}

static std::vector<char> input;

static unsigned int partA();
static unsigned int partB();

static void loadResources();

int main()
{
    std::cout << "Advent of Code 2026 | Day 02" << std::endl;

    loadResources();

    unsigned int result;

    {
        std::cout << "Part A:" << std::endl;

        using clock = std::chrono::steady_clock;
        const auto start = clock::now();

        result = partA();

        const auto end = clock::now();
        const auto elapsed_ns = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();

        std::cout << result;
        std::cout << " (time: " << elapsed_ns << "ns, " << elapsed_ns / 1e6 << "ms)" << std::endl;
    }

    {
        std::cout << "Part B:" << std::endl;

        using clock = std::chrono::steady_clock;
        const auto start = clock::now();

        result = partB();

        const auto end = clock::now();
        const auto elapsed_ns = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();

        std::cout << result;
        std::cout << " (time: " << elapsed_ns << "ns, " << elapsed_ns / 1e6 << "ms)" << std::endl;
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


void loadResources()
{
    namespace fs = std::filesystem;

    std::filesystem::path path(BASE_PATH / "res/input");

    std::error_code ec;
    const auto fileSize = fs::file_size(path, ec);
    if (ec || fileSize == 0)
    {
        std::cerr << "Could not open file!" << std::endl;
        return;
    }

    std::ifstream file(path, std::ios::binary);
    if (!file)
    {
        std::cerr << "Could not open file!" << std::endl;
        return;
    }

    input.resize(fileSize);
    if (!file.read(input.data(), static_cast<std::streamsize>(fileSize)))
        input.resize(static_cast<size_t>(file.gcount()));

    while (!input.empty() && std::isspace(static_cast<unsigned char>(input.back())))
    {
        input.pop_back();
    }
}