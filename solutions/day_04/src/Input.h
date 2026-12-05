#pragma once
#include <filesystem>
#include <unordered_map>

#include "filereader/FileReader.h"
#include "Barcode.h"

#ifndef SOURCE_DIR
    #define SOURCE_DIR ""
#endif
#define BASE_PATH std::filesystem::path{SOURCE_DIR}

static std::vector<Barcode> GetProcessedInputPartA()
{
    const std::filesystem::path path = BASE_PATH / "res/input";

    const FileReader::FileData fileData = FileReader::ReadFile(path);

    std::vector<Barcode> barcodes;
    barcodes.reserve(fileData.content.size());

    for (const auto& line: fileData.content)
    {
        Barcode barcode;
        barcode.code = line;
        std::unordered_map<char, int> map;

        for (int i = 0; i < barcode.code.size(); ++i)
        {
            const char& character = barcode.code[i];
            const int index = i + 1;

            switch (character)
            {
            case '?':
                ++barcode.numMissing;
                barcode.indices.push_back(0);
                break;
            case 'r':
                map['r'] += 1;
                ++barcode.numLetters;
                barcode.indices.push_back(index);
                break;
            case 'o':
                map['o'] += 1;
                ++barcode.numLetters;
                barcode.indices.push_back(index);
                break;
            case 'y':
                map['y'] += 1;
                ++barcode.numLetters;
                barcode.indices.push_back(index);
                break;
            case 'g':
                map['g'] += 1;
                ++barcode.numLetters;
                barcode.indices.push_back(index);
                break;
            case 'b':
                map['b'] += 1;
                ++barcode.numLetters;
                barcode.indices.push_back(index);
                break;
            case 'v':
                map['v'] += 1;
                ++barcode.numLetters;
                barcode.indices.push_back(index);
                break;
            }
            barcode.numUniqueLetters = map.size();
        }
        barcodes.push_back(barcode);
    }

    return barcodes;
}

static std::vector<Barcode> GetProcessedInputPartB()
{
    const std::filesystem::path path = BASE_PATH / "res/input";

    const FileReader::FileData fileData = FileReader::ReadFile(path);

    std::vector<Barcode> barcodes;
    barcodes.reserve(1);

    Barcode barcode;

    for (const auto& line: fileData.content)
    {
        barcode.code += line;
    }

    std::unordered_map<char, int> map;

    for (int i = 0; i < barcode.code.size(); ++i)
    {
        const char& character = barcode.code[i];
        const int index = i + 1;

        switch (character)
        {
        case '?':
            ++barcode.numMissing;
            barcode.indices.push_back(0);
            break;
        case 'r':
            map['r'] += 1;
            ++barcode.numLetters;
            barcode.indices.push_back(index);
            break;
        case 'o':
            map['o'] += 1;
            ++barcode.numLetters;
            barcode.indices.push_back(index);
            break;
        case 'y':
            map['y'] += 1;
            ++barcode.numLetters;
            barcode.indices.push_back(index);
            break;
        case 'g':
            map['g'] += 1;
            ++barcode.numLetters;
            barcode.indices.push_back(index);
            break;
        case 'b':
            map['b'] += 1;
            ++barcode.numLetters;
            barcode.indices.push_back(index);
            break;
        case 'v':
            map['v'] += 1;
            ++barcode.numLetters;
            barcode.indices.push_back(index);
            break;
        }
        barcode.numUniqueLetters = map.size();
    }
    barcodes.push_back(barcode);

    return barcodes;
}