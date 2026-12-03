#include "controller.h"

void takeInput(Command &result)
{
    result = Command{};

    std::cin >> result.command;
    if (!std::cin)
    {
        result.command = 'q';
        return;
    }

    if (result.command == 'o' || result.command == 'f')
    {
        std::cin >> result.inputRow >> result.inputCol;
        if (!std::cin)
        {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            result.command = '\0';
        }
    }
}