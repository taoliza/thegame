#ifndef HUD_H
#define HUD_H

#include "raylib.h"
#include "player.h"
#include "world.h"
#include "enemy.h"

typedef struct {
    RenderTexture2D rt;
} hud_t;

void hud_init(hud_t *h, int w, int hgt);
void hud_shutdown(hud_t *h);
void hud_draw_2d(const hud_t *h, const player_t *p, int enemiesAlive);
void hud_draw_minimap(hud_t *h, const world_t *w, const player_t *p, const enemy_list_t *enemies);

#endif // HUD_H
