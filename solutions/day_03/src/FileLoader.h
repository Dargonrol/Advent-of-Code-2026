#pragma once
#include <fstream>
#include <filesystem>
#include <iostream>

#include "Field.h"
#include "InputData.h"

#ifndef SOURCE_DIR
    #define SOURCE_DIR ""
#endif
#define BASE_PATH std::filesystem::path{SOURCE_DIR}

namespace FileLoader
{
    inline InputData GetResource()
    {
        std::ifstream file(BASE_PATH / "res/input");
        if (!file)
        {
            std::cerr << "Could not open file!" << std::endl;
            return {};
        }

        std::vector<std::string> lines;
        {
            std::string line;

            while (std::getline(file, line))
            {
                if (!line.empty() && line.back() == '\r')
                    line.pop_back();

                lines.push_back(std::move(line));
            }
        }

        InputData data;
        data.rowLength = lines[0].size();

        for (const auto& line: lines)
        {
            for (const auto& character: line)
            {
                if (character == '.')
                    { data.data.push_back(Field::GRASS); continue; }
                if (character == '#')
                    data.data.push_back(Field::TREE);
            }
        }

        return data;
    }
}
