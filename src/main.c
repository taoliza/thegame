#include "raylib.h"
#include "game.h"
#include "config.h"

int main(void) {
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_RESIZABLE);
    InitWindow(CFG_WINDOW_WIDTH, CFG_WINDOW_HEIGHT, CFG_WINDOW_TITLE);
    SetTargetFPS(60);

    game_state_t game;
    game_init(&game);

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        game_update(&game, dt);

        BeginDrawing();
        ClearBackground(BLACK);
        game_draw(&game);
        EndDrawing();
    }

    game_shutdown(&game);
    CloseWindow();
    return 0;
}