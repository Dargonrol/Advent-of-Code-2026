#pragma once
#include <string>
#include <cstdint>
#include <vector>

struct Barcode
{
    std::string code;
    std::vector<int> indices;
    uint8_t numLetters = 0;
    uint8_t numUniqueLetters = 0;
    uint8_t numMissing = 0;
};