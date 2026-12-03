#pragma once
#include <cstddef>
#include <cstdint>
#include <vector>

enum class Field : uint8_t; // fwd declare

struct InputData
{
    std::size_t rowLength;
    std::vector<Field> data;
};