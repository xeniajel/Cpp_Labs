#include "logic.h"
#include <chrono>

GameState createInitialGameState()
{
    GameState state{};

    auto time = std::chrono::system_clock::now();
    size_t timeAsNumber = time.time_since_epoch().count();
    state.rngstate.seed(static_cast<unsigned int>(timeAsNumber));

    return state;
}

void plantMines(GameState &state, size_t row, size_t col)
{
    size_t plantedMines{};
    size_t pickedCellIndex = findCellIndex(row, col, state);
    std::uniform_int_distribution<size_t> distribution{0, state.rows * state.cols - 1};

    while (true)
    {
        if (plantedMines == state.mines)
        {
            break;
        }
        size_t randomIndex = distribution(state.rngstate);

        if (randomIndex == pickedCellIndex || state.field[randomIndex].isMine)
        {
            continue;
        }
        state.field[randomIndex].isMine = true;
        plantedMines++;
    }
}

void countNeighbours(GameState &state)
{
    for (int row = 0; row < static_cast<int>(state.rows); row++)
    {
        for (int col = 0; col < static_cast<int>(state.cols); col++)
        {
            int count = 0;
            for (int dr = -1; dr < 2; dr++)
            {
                for (int dc = -1; dc < 2; dc++)
                {
                    if (dr == 0 && dc == 0)
                    {
                        continue;
                    }
                    int nr = row + dr;
                    int nc = col + dc;
                    if (!isInside(nr, nc, state))
                    {
                        continue;
                    }
                    if (state.field[findCellIndex(nr, nc, state)].isMine)
                    {
                        count++;
                    }
                }
            }
            state.field[findCellIndex(row, col, state)].neighbours = count;
        }
    }
}

void openCell(GameState &state, size_t row, size_t col)
{
    Cell &cell = state.field[findCellIndex(row, col, state)];
    if (cell.opened || cell.flagged)
    {
        return;
    }
    cell.opened = true;

    if (cell.isMine)
    {
        state.status = GAMEOVER;
        return;
    }
    if (cell.neighbours != 0)
    {
        return;
    }

    for (int dr = -1; dr < 2; dr++)
    {
        for (int dc = -1; dc < 2; dc++)
        {
            if (dr == 0 && dc == 0)
            {
                continue;
            }
            int nr = static_cast<int>(row) + dr;
            int nc = static_cast<int>(col) + dc;
            if (!isInside(nr, nc, state))
            {
                continue;
            }
            openCell(state, nr, nc);
        }
    }
}

void toggleFlag(GameState &state, size_t row, size_t col)
{
    Cell &cell = state.field[findCellIndex(row, col, state)];
    if (!cell.opened)
    {
        cell.flagged = !cell.flagged;
    }
}

bool checkWin(const GameState &state)
{
    for (const Cell &cell : state.field)
    {
        if (!cell.isMine && !cell.opened)
        {
            return false;
        }
    }
    return true;
}

void handleOpen(GameState &state, size_t row, size_t col)
{
    if (state.status == START)
    {
        plantMines(state, row, col);
        countNeighbours(state);
        state.status = PLAYING;
    }

    openCell(state, row, col);

    if (state.status == PLAYING && checkWin(state))
    {
        state.status = WIN;
    }
}

void applyCommand(GameState &state, char command, size_t row, size_t col)
{
    if (command != 'o' && command != 'f')
    {
        return;
    }
    if (row >= state.rows || col >= state.cols)
    {
        return;
    }
    if (state.status == WIN || state.status == GAMEOVER)
    {
        return;
    }

    if (command == 'o')
    {
        handleOpen(state, row, col);
    }
    else
    {
        toggleFlag(state, row, col);
    }
}