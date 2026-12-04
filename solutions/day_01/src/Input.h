#pragma once
#include <filesystem>
#include <filereader/FileReader.h>

#ifndef SOURCE_DIR
    #define SOURCE_DIR ""
#endif
#define BASE_PATH std::filesystem::path{SOURCE_DIR}

static std::vector<int> GetProcessedResource()
{
    const std::filesystem::path path = BASE_PATH / "res/input";

    const FileReader::FileData fileData = FileReader::ReadFile(path);

    std::vector<int> input;
    input.reserve(fileData.content.size());

    for (const auto& line: fileData.content)
    {
        input.push_back(std::stoi(line));
    }
    return input;
}