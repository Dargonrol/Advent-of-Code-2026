#pragma once
#include <filesystem>

#include "filereader/FileReader.h"

#ifndef SOURCE_DIR
    #define SOURCE_DIR ""
#endif
#define BASE_PATH std::filesystem::path{SOURCE_DIR}

static std::vector<std::string> GetProcessedInput()
{
    const std::filesystem::path path = BASE_PATH / "res/input";

    const FileReader::FileData fileData = FileReader::ReadFile(path);

    return fileData.content;
}