#pragma once

#include <filesystem>

#include "Action.h"
#include "filereader/FileReader.h"

#ifndef SOURCE_DIR
    #define SOURCE_DIR ""
#endif
#define BASE_PATH std::filesystem::path{SOURCE_DIR}

static std::vector<Action> GetProcessedInputs()
{
    const std::filesystem::path path = BASE_PATH / "res/input";

    const FileReader::FileData fileData = FileReader::ReadFile(path);

    std::vector<Action> actions;
    size_t pos = 0;

    for (const auto& line: fileData.content)
    { // [*6] [1->9] [9] [3] [0->4] [oct] [bksp] [/3] [*5]
        while (pos < line.size())
        {
            const size_t openBracket = line.find('[', pos);
            if (openBracket == std::string::npos)
                break;

            const size_t closeBacket = line.find(']', openBracket + 1);
            if (closeBacket == std::string::npos)
                break;

            std::string token = line.substr(openBracket + 1, closeBacket - (openBracket + 1));
            pos = closeBacket + 1;

            if (token == "oct")
            {
                actions.push_back({.operation = Operation::OCTA_DEC, .operantA = 0, .operantB = 0});
                continue;
            }

            if (token == "bksp")
            {
                actions.push_back({.operation = Operation::DELETE, .operantA = 0, .operantB = 0});
                continue;
            }

            if (const auto arrow = token.find("->"); arrow != std::string::npos)
            {
                std::string operantA = token.substr(0, arrow);
                std::string operantB = token.substr(arrow + 2);

                const int a = std::stoi(std::string(operantA));
                const int b = std::stoi(std::string(operantB));

                actions.push_back({.operation = Operation::REPLACE, .operantA = a, .operantB = b});
                continue;
            }

            if (const auto asterisk = token.find('*'); asterisk != std::string::npos)
            {
                const int a = std::stoi(std::string(token.substr(asterisk + 1)));
                actions.push_back({.operation = Operation::MULTIPLY, .operantA = a, .operantB = 0});
                continue;
            }

            if (const auto slash = token.find('/'); slash != std::string::npos)
            {
                const int a = std::stoi(std::string(token.substr(slash + 1)));
                actions.push_back({.operation = Operation::DIVIDE, .operantA = a, .operantB = 0});
                continue;
            }

            const int a = std::stoi(std::string(token));
            actions.push_back({.operation = Operation::PUSH, .operantA = a, .operantB = 0});
        }
    }

    return actions;
}