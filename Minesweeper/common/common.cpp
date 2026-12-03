#include "common.h"

size_t findCellIndex(size_t row, size_t col, const GameState &state)
{
    return row * state.cols + col;
}

bool isInside(int r, int c, const GameState &state)
{
    return r >= 0 && c >= 0 &&
           r < static_cast<int>(state.rows) &&
           c < static_cast<int>(state.cols);
}

size_t countFlags(const GameState &state)
{
    size_t count = 0;
    for (const Cell &cell : state.field)
    {
        if (cell.flagged)
        {
            count++;
        }
    }
    return count;
}