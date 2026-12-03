#include "graphic.h"

void printBoard(const GameState &state)
{
    std::cout << "\nMines left: "
              << static_cast<int>(state.mines) - static_cast<int>(countFlags(state))
              << "\n\n    ";
    for (size_t col = 0; col < state.cols; col++)
    {
        std::cout << col << ' ';
    }
    std::cout << "\n\n";

    for (size_t row = 0; row < state.rows; row++)
    {
        std::cout << row << "   ";
        for (size_t col = 0; col < state.cols; col++)
        {
            const Cell &cell = state.field[findCellIndex(row, col, state)];
            char symbol = '#';
            if (cell.flagged)
            {
                symbol = 'F';
            }
            else if (cell.opened)
            {
                if (cell.isMine)
                {
                    symbol = '*';
                }
                else if (cell.neighbours == 0)
                {
                    symbol = '.';
                }
                else
                {
                    symbol = static_cast<char>('0' + cell.neighbours);
                }
            }
            else if (state.status == GAMEOVER && cell.isMine)
            {
                symbol = '*';
            }
            std::cout << symbol << ' ';
        }
        std::cout << '\n';
    }
    std::cout << '\n';
}

void printStatus(const GameState &state)
{
    if (state.status == WIN)
    {
        std::cout << "You won!\n";
    }
    else if (state.status == GAMEOVER)
    {
        std::cout << "Game over!\n";
    }
}

void printHelp()
{
    std::cout << "o row col - open, f row col - flag, n - new game, q - quit: ";
}