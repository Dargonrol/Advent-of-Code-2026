#pragma once
#include <filesystem>
#include <filereader/FileReader.h>

#ifndef SOURCE_DIR
    #define SOURCE_DIR ""
#endif
#define BASE_PATH std::filesystem::path{SOURCE_DIR}

static std::vector<char> GetProcessedResource()
{
    const std::filesystem::path path = BASE_PATH / "res/input";

    const FileReader::FileData fileData = FileReader::ReadFile(path);

    std::vector<char> input(fileData.content[0].begin(), fileData.content[0].end());

    while (!input.empty() && std::isspace(static_cast<unsigned char>(input.back())))
    {
        input.pop_back();
    }

    return input;
}