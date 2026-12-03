#pragma once
#include "common.h"
#include <cstddef>

GameState createInitialGameState();

void plantMines(GameState &state, size_t row, size_t col);

void countNeighbours(GameState &state);

void openCell(GameState &state, size_t row, size_t col);

void toggleFlag(GameState &state, size_t row, size_t col);

bool checkWin(const GameState &state);

void handleOpen(GameState &state, size_t row, size_t col);

void applyCommand(GameState &state, char command, size_t row, size_t col);

