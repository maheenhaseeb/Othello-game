#include "gui.h"
#include "raylib.h"
#include <iostream>

using namespace std;

const int CELL = 80;

void runReversiGUI() {
    InitWindow(640, 640, "Reversi");
    Board game;
    int currentplayer = 1;

    while (!WindowShouldClose()) {
        // Mouse input
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            int col = GetMouseX() / CELL;
            int row = GetMouseY() / CELL;

            if (game.Valid(row, col, currentplayer)) {
                game.placepiece(row, col, currentplayer);
                currentplayer = (currentplayer == 1 ? 2 : 1);
            }
        }

        // Draw board
        BeginDrawing();
        ClearBackground(RAYWHITE);

        for (int r = 0; r < 8; r++) {
            for (int c = 0; c < 8; c++) {
                DrawRectangle(c * CELL, r * CELL, CELL, CELL,
                              ((r + c) % 2 == 0) ? DARKGREEN : GREEN);

                int cell = game.getpiececolor(r, c);
                if (cell == 1)
                    DrawCircle(c * CELL + CELL / 2, r * CELL + CELL / 2, 30, BLACK);
                else if (cell == 0)
                    DrawCircle(c * CELL + CELL / 2, r * CELL + CELL / 2, 30, WHITE);
            }
        }

        EndDrawing();
    }

    CloseWindow();
}



