#pragma once
#include <filesystem>
#include <filereader/FileReader.h>

#include "Field.h"
#include "InputData.h"

#ifndef SOURCE_DIR
    #define SOURCE_DIR ""
#endif
#define BASE_PATH std::filesystem::path{SOURCE_DIR}

static InputData GetProcessedResource()
{
    const std::filesystem::path path = BASE_PATH / "res/input";

    const FileReader::FileData fileData = FileReader::ReadFile(path);

    InputData inputData;
    inputData.rowLength = fileData.content[0].size();
    inputData.data.reserve(inputData.rowLength * fileData.content.size());

    for (const auto& line: fileData.content)
    {
        for (const auto& character: line)
        {
            if (character == '.')
            { inputData.data.push_back(Field::GRASS); continue; }
            if (character == '#')
                inputData.data.push_back(Field::TREE);
        }
    }
    return inputData;
}