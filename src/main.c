// Space Invaders Raylib - Main Entry
#include "game.h"
#include "draw.h"
#include <raylib.h>
#include <stdio.h>

int main(void) {
    InitWindow(SCREEN_W, SCREEN_H, "Space Invaders - Raylib");
    SetTargetFPS(60);

    Game game;
    initGame(&game);

    while (!WindowShouldClose()) {
        // Input
        if (IsKeyPressed(KEY_R)) {
            initGame(&game);
        }
        if (IsKeyPressed(KEY_P) && !game.gameOver && !game.victory) {
            game.paused = !game.paused;
        }

        if (!game.paused && !game.gameOver && !game.victory) {
            if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) {
                game.player.x -= PLAYER_SPEED;
                if (game.player.x < 0) game.player.x = 0;
            }
            if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) {
                game.player.x += PLAYER_SPEED;
                if (game.player.x + PLAYER_W > SCREEN_W) game.player.x = SCREEN_W - PLAYER_W;
            }
            if (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) {
                fireBullet(&game);
            }
        }

        // Update
        float dt = GetFrameTime();
        updateGame(&game, dt);

        // Draw
        BeginDrawing();
        drawGame(&game);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
