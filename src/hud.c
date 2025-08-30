#include "hud.h"
#include "player.h"
#include "enemy.h"
#include "world.h"
#include "assets.h"
#include "config.h"

void hud_init(hud_t *h, int w, int hgt) {
    (void)w; (void)hgt; // not used for now
    h->rt = LoadRenderTexture(256, 256);
}

void hud_shutdown(hud_t *h) {
    if (h->rt.id) UnloadRenderTexture(h->rt);
}

void hud_draw_2d(const hud_t *h, const player_t *p, int enemiesAlive) {
    (void)h;
    DrawText(TextFormat("HP: %d", p->health), 20, 20, 20, LIME);
    DrawText(TextFormat("Ammo: %d", p->ammo), 20, 45, 20, SKYBLUE);
    DrawText(TextFormat("Enemies: %d", enemiesAlive), 20, 70, 20, ORANGE);
    // Crosshair
    int cx = GetScreenWidth()/2, cy = GetScreenHeight()/2;
    DrawLine(cx-8, cy, cx+8, cy, RED);
    DrawLine(cx, cy-8, cx, cy+8, RED);
}

void hud_draw_minimap(hud_t *h, const world_t *w, const player_t *p, const enemy_list_t *enemies) {
    BeginTextureMode(h->rt);
    ClearBackground((Color){20,20,20,255});
    // draw walls
    for (int y=0;y<w->height;y++) for (int x=0;x<w->width;x++) {
        Color col = world_is_wall(w,x,y) ? (Color){120,120,120,255} : (Color){40,40,40,255};
        DrawRectangle(x*CFG_MINIMAP_SCALE, y*CFG_MINIMAP_SCALE, CFG_MINIMAP_SCALE, CFG_MINIMAP_SCALE, col);
    }
    // player
    DrawCircle((int)(p->cam.position.x*CFG_MINIMAP_SCALE), (int)(p->cam.position.z*CFG_MINIMAP_SCALE), 3, YELLOW);
    // enemies
    for (int i=0;i<enemies->count;i++) {
        const enemy_t *e = &enemies->data[i];
        if (e->state == ENEMY_DEAD) continue;
        DrawCircle((int)(e->pos.x*CFG_MINIMAP_SCALE), (int)(e->pos.z*CFG_MINIMAP_SCALE), 2, RED);
    }
    EndTextureMode();
    DrawTexturePro(h->rt.texture, (Rectangle){0,0,(float)h->rt.texture.width,-(float)h->rt.texture.height},
                   (Rectangle){ GetScreenWidth()-h->rt.texture.width-20.0f, 20, (float)h->rt.texture.width, (float)h->rt.texture.height },
                   (Vector2){0,0}, 0.0f, WHITE);
}
