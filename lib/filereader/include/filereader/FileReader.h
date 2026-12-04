#pragma once
#include <filesystem>
#include <fstream>
#include <iostream>
#include <vector>
#include <string>

namespace FileReader
{
    struct FileData
    {
        std::string filename;
        std::string fileExtension;
        size_t fileSizeBytes;

        std::vector<std::string> content;
    };

    inline FileData ReadFile(const std::filesystem::path& path)
    {
        std::error_code ec;
        if (!std::filesystem::exists(path, ec) || !std::filesystem::is_regular_file(path, ec))
        {
            std::cerr << "File not found or is not a regular file!" << std::endl;
            return {};
        }

        FileData data;
        data.filename = path.filename().string();
        data.fileExtension = path.extension().string();
        data.fileSizeBytes = std::filesystem::file_size(path, ec);
        if (ec)
            data.fileSizeBytes = 0;

        constexpr size_t avgBytesPerLine = 40;
        if (data.fileSizeBytes > 0)
            data.content.reserve(std::max<size_t>(1, data.fileSizeBytes / avgBytesPerLine));

        std::ifstream file(path, std::ios::in);

        if (!file.is_open())
        {
            std::cerr << "File could not be opened! " << path.string() << std::endl;
            return data;
        }

        std::string line;
        while (std::getline(file, line))
        {
            if (!line.empty() && line.back() == '\r')
                line.pop_back();

            data.content.push_back(std::move(line));
        }

        if (file.bad())
        {
            std::cerr << "Reading error while reading: " << path.string() << std::endl;
            return data;
        }

        return data;
    }
}
