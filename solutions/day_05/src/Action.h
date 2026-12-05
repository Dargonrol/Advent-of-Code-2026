#pragma once
#include <string>

enum class Operation
{
    PUSH,       // [A]      pushes A into display
    MULTIPLY,  // [*A]     multiplies display by A
    DIVIDE,     // [/A]     divides display by A
    REPLACE,    // [A->B]   replaces all instances of A by B
    OCTA_DEC,   // [oct]    convert display contents into octa decimal
    DELETE      // [bksp]   removes the rightmost digit from the display
};

namespace
{
    int decimalToOctal(int n)
    {
        if (n == 0)
            return 0;

        int octalNum[100];
        int i = 0;

        while (n > 0)
        {
            octalNum[i++] = n % 8;
            n /= 8;
        }

        std::string tmpString;
        // Print digits in reverse order
        for (int j = i - 1; j >= 0; j--)
            tmpString.push_back(std::to_string(octalNum[j])[0]);

        return std::stoi(tmpString);
    }
}


struct Action
{
    Operation operation;
    int operantA;
    int operantB;


    void ApplyOperationOnNumber(int& number) const
    {
        switch (operation)
        {
        case Operation::PUSH:
            if (number == 0)
                number = operantA;
            else
                number = number * 10 + operantA;
            break;

        case Operation::MULTIPLY:
            number *= operantA;
            break;

        case Operation::DIVIDE:
            if (operantA == 0)
                break;
            number /= operantA;
            break;

        case Operation::REPLACE:
            {
                std::string numberString = std::to_string(number);
                const char operantAChar = static_cast<char>('0' + operantA);
                const char operantBChar = static_cast<char>('0' + operantB);

                for (char& ch: numberString)
                {
                    if (ch == operantAChar)
                        ch = operantBChar;
                }

                number = std::stoi(numberString);
                break;
            }

        case Operation::OCTA_DEC:
            number = decimalToOctal(number);
            break;

        case Operation::DELETE:
            {
                if (number == 0)
                    break;
                std::string tmpString = std::to_string(number);
                tmpString.pop_back();
                if (tmpString.empty())
                    number = 0;
                else
                    number = std::stoi(tmpString);
                break;
            }
        }
    }
};