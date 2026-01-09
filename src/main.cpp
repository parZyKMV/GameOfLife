/*******************************************************************************************
*
*   raylib [core] example - 3d camera fps
*
*   Example complexity rating: [★★★☆] 3/4
*
*   Example originally created with raylib 5.5, last time updated with raylib 5.5
*
*   Example contributed by Agnis Aldiņš (@nezvers) and reviewed by Ramon Santamaria (@raysan5)
*
*   Example licensed under an unmodified zlib/libpng license, which is an OSI-certified,
*   BSD-like license that allows static linking with closed source software
*
*   Copyright (c) 2025 Agnis Aldiņš (@nezvers)
*
********************************************************************************************/

#include "raylib.h"
#include "resource_dir.h"
#include <vector>

const int screenWidth = 800;
const int screenHeight = 800;

const int gridWidth = 80;
const int gridHeight = 80;

const float cellWidth = (float)screenWidth / gridWidth;
const float cellHeight = (float)screenHeight / gridHeight;

using Cells = std::vector<bool>;

bool ReadCell(int x, int y, const Cells& cells)
{
    if (x < 0) x = gridWidth - 1;
    else if (x > gridWidth - 1) x = 0;
    if (y < 0) y = gridHeight - 1;
    else if (y > gridHeight - 1) y = 0;
    return cells[y * gridWidth + x];
}

void WriteCell(int x, int y, bool value, Cells& cells)
{
    cells[y * gridWidth + x] = value;
}

void RandomizeCells(Cells& cells)
{
    for (int i = 0; i < cells.size(); i++)
    {
        cells[i] = (GetRandomValue(0, 1) == 1);
    }
}

int CountLiveNeighbors(int x, int y, const Cells& cells)
{
    int count = 0;

    for (int oy = -1; oy <= 1; oy++)
    {
        for (int ox = -1; ox <= 1; ox++)
        {
            if (ox == 0 && oy == 0) continue;
            if (ReadCell(x + ox, y + oy, cells)) count++;
        }
    }

    return count;
}

int main()
{
    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);
    InitWindow(screenWidth, screenHeight, "Game of Life");
    SearchAndSetResourceDir("resources");
    SetTargetFPS(60);

    Cells currentGeneration(gridWidth * gridHeight);
    Cells nextGeneration(gridWidth * gridHeight);

    RandomizeCells(currentGeneration);

    while (!WindowShouldClose())
    {
        std::fill(nextGeneration.begin(), nextGeneration.end(), false);

        if (GetKeyPressed() == KEY_SPACE)
        {
            RandomizeCells(currentGeneration);
        }

        for (int y = 0; y < gridHeight; y++)
        {
            for (int x = 0; x < gridWidth; x++)
            {
                int count = CountLiveNeighbors(x, y, currentGeneration);
                bool isAlive = ReadCell(x, y, currentGeneration);

                if (isAlive)
                {
                    if (count == 2 || count == 3)
                        WriteCell(x, y, true, nextGeneration);
                }
                else
                {
                    if (count == 3)
                        WriteCell(x, y, true, nextGeneration);
                }
            }
        }

        BeginDrawing();
        ClearBackground(BLACK);

        for (int y = 0; y < gridHeight; y++)
        {
            for (int x = 0; x < gridWidth; x++)
            {
                if (ReadCell(x, y, currentGeneration))
                {
                    DrawRectangle(
                        (int)(x * cellWidth),
                        (int)(y * cellHeight),
                        (int)cellWidth,
                        (int)cellHeight,
                        RAYWHITE
                    );
                }
            }
        }

        DrawText("SPACE: Randomize", 10, 10, 20, GRAY);
        DrawFPS(10, 40);

        EndDrawing();

        currentGeneration = nextGeneration;
    }

    CloseWindow();
    return 0;
}
