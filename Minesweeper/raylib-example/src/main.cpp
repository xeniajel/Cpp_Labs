#include "raylib.h"
#include "logic.h"

int main()
{
	GameState state = createInitialGameState();

	constexpr int cellSize = 60;
	constexpr int headerHeight = 60;
	constexpr int width = static_cast<int>(state.cols) * cellSize;
	constexpr int height = static_cast<int>(state.rows) * cellSize + headerHeight;

	InitWindow(width, height, "Minesweeper");
	SetTargetFPS(60);

	while (!WindowShouldClose())
	{
		if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) || IsMouseButtonPressed(MOUSE_BUTTON_RIGHT))
		{
			int mouseX = GetMouseX();
			int mouseY = GetMouseY();

			if (mouseX >= 0 && mouseY >= headerHeight)
			{
				size_t col = static_cast<size_t>(mouseX / cellSize);
				size_t row = static_cast<size_t>((mouseY - headerHeight) / cellSize);
				char command = IsMouseButtonPressed(MOUSE_BUTTON_LEFT) ? 'o' : 'f';
				applyCommand(state, command, row, col);
			}
		}

		if (IsKeyPressed(KEY_N))
		{
			state = createInitialGameState();
		}

		BeginDrawing();
		ClearBackground(RAYWHITE);

		int minesLeft = static_cast<int>(state.mines) - static_cast<int>(countFlags(state));
		std::string info = "Mines: " + std::to_string(minesLeft);
		DrawText(info.c_str(), 10, 15, 30, BLACK);

		if (state.status == WIN)
		{
			DrawText("You won! (N)", width / 2, 15, 30, DARKGREEN);
		}
		else if (state.status == GAMEOVER)
		{
			DrawText("Game over! (N)", width / 2, 15, 30, RED);
		}

		for (size_t row = 0; row < state.rows; row++)
		{
			for (size_t col = 0; col < state.cols; col++)
			{
				const Cell &cell = state.field[findCellIndex(row, col, state)];
				int x = static_cast<int>(col) * cellSize;
				int y = static_cast<int>(row) * cellSize + headerHeight;

				if (cell.opened)
				{
					DrawRectangle(x, y, cellSize, cellSize, LIGHTGRAY);
					if (cell.isMine)
					{
						DrawCircle(x + cellSize / 2, y + cellSize / 2, cellSize / 4.0f, RED);
					}
					else if (cell.neighbours > 0)
					{
						std::string text = std::to_string(cell.neighbours);
						DrawText(text.c_str(), x + cellSize / 3, y + cellSize / 5, cellSize * 3 / 5, BLUE);
					}
				}
				else
				{
					DrawRectangle(x, y, cellSize, cellSize, GRAY);
					if (cell.flagged)
					{
						DrawText("F", x + cellSize / 3, y + cellSize / 5, cellSize * 3 / 5, RED);
					}
					else if (state.status == GAMEOVER && cell.isMine)
					{
						DrawCircle(x + cellSize / 2, y + cellSize / 2, cellSize / 4.0f, BLACK);
					}
				}
				DrawRectangleLines(x, y, cellSize, cellSize, DARKGRAY);
			}
		}

		EndDrawing();
	}

	CloseWindow();
}