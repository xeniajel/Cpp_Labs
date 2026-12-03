#pragma once

#include <cstddef>
#include<array>
#include <random>

using RNGState = std::mt19937;

struct Cell
{
    bool isMine = false;
    int neighbours = 0;
    bool opened = false;
    bool flagged = false;
};

enum GameStatus
{
    START,
    PLAYING,
    WIN,
    GAMEOVER,
};

struct GameState
{
    static constexpr size_t rows = 10;
    static constexpr size_t cols = 10;
    static constexpr size_t mines = 10;
    std::array<Cell, rows * cols> field;
    GameStatus status = START;
    RNGState rngstate;
};

size_t findCellIndex(size_t row, size_t col, const GameState &state);

bool isInside(int r, int c, const GameState &state);

size_t countFlags(const GameState &state);