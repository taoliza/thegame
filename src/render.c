#include "render.h"
#include "raylib.h"

void render_scene(const game_state_t* g) { (void)g; }
void render_hud(const game_state_t* g) { (void)g; DrawFPS(GetScreenWidth()-100, 10); }
