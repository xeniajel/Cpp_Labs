#include "logic.h"
#include "common.h"
#include "graphic.h"
#include "controller.h"

int main()
{
    GameState state = createInitialGameState();

    while (true)
    {
        printBoard(state);
        printStatus(state);
        printHelp();

        Command input{};
        takeInput(input);

        if (input.command == 'q')
        {
            break;
        }
        if (input.command == 'n')
        {
            state = createInitialGameState();
            continue;
        }

        applyCommand(state, input.command, input.inputRow, input.inputCol);
    }
}