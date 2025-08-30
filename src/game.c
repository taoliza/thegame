#include "game.h"
#include "world.h"
#include "player.h"
#include "enemy.h"
#include "hud.h"
#include "assets.h"
#include "config.h"
#include "raymath.h"
#include <stddef.h>

typedef struct pickup_s {
    Vector3 pos; bool isHealth; bool active;
} pickup_t;

typedef struct {
    world_t world;
    enemy_spawns_t spawns;
    enemy_list_t enemies;
    player_t player;
    hud_t hud;
    pickup_t pickups[32]; int pickupCount;
    bool playing;
    float damageFlash; // seconds remaining for red hit flash
} core_t;

static core_t core;

void game_init(game_state_t* g) {
    (void)g;
    assets_init();
    // load level
    if (!world_load_from_ascii("levels/level1.txt", &core.world, &core.spawns)) {
        TraceLog(LOG_ERROR, "No se pudo cargar el nivel: levels/level1.txt");
        // Fallback: small default world 3x3 with player at center
        core.world.width = 3; core.world.height = 3;
        core.world.tiles = MemAlloc(core.world.width*core.world.height);
        for (int i=0;i<core.world.width*core.world.height;i++) core.world.tiles[i] = (i%3==0||i%3==2||i<3||i>=6)?'#':'.';
        core.world.playerSpawn = (Vector3){1.5f, 0.0f, 1.5f};
        core.spawns.data=NULL; core.spawns.count=0; core.spawns.capacity=0;
    }
    enemies_init(&core.enemies);
    enemies_spawn_from(&core.world, &core.spawns, &core.enemies);
    player_init(&core.player, core.world.playerSpawn);
    hud_init(&core.hud, GetScreenWidth(), GetScreenHeight());
    core.playing = false;
    core.damageFlash = 0.0f;
}

static void start_play_mode(void) {
    DisableCursor();
    core.playing = true;
}

static void stop_play_mode(void) {
    EnableCursor();
    core.playing = false;
}

void game_update(game_state_t* g, float dt) {
    (void)g;
    if (IsKeyPressed(KEY_F1)) { if (core.playing) stop_play_mode(); else start_play_mode(); }
    if (core.playing) {
        player_apply_mouse(&core.player);
        player_update(&core.player, &core.world, dt);
        enemies_update(&core.enemies, &core.world, core.player.cam.position, dt);

        // enemy melee attacks on proximity
        for (int i=0;i<core.enemies.count;i++) {
            enemy_t *e = &core.enemies.data[i];
            if (e->state == ENEMY_DEAD) continue;
            float d = Vector3Distance(e->pos, core.player.cam.position);
            if (d < CFG_ENEMY_ATTACK_RANGE && e->attackCooldown <= 0.0f) {
                e->attackCooldown = CFG_ENEMY_ATTACK_COOLDOWN;
                if (core.player.health > 0) {
                    core.player.health -= CFG_ENEMY_DAMAGE;
                    if (core.player.health < 0) core.player.health = 0;
                }
                core.damageFlash = 0.2f;
                PlaySound(g_assets.sfxHit);
            }
        }

        // shooting
        if (core.player.wantShoot && core.player.fireCooldown <= 0 && core.player.ammo > 0) {
            core.player.fireCooldown = CFG_FIRE_COOLDOWN_S;
            core.player.ammo--;
            PlaySound(g_assets.sfxShoot);
            Vector3 rayDir = Vector3Normalize(Vector3Subtract(core.player.cam.target, core.player.cam.position));
            Vector3 hit; int idx = enemies_ray_hit(&core.enemies, core.player.cam.position, rayDir, CFG_HITSCAN_RANGE, &hit);
            if (idx >= 0) {
                core.enemies.data[idx].health -= 15;
                PlaySound(g_assets.sfxHit);
                if (core.enemies.data[idx].health <= 0) {
                    core.enemies.data[idx].state = ENEMY_DEAD;
                    PlaySound(g_assets.sfxEnemyDie);
                    // spawn pickup
                    if (core.pickupCount < 32) {
                        core.pickups[core.pickupCount++] = (pickup_t){ .pos = core.enemies.data[idx].pos, .isHealth = (GetRandomValue(0,1)==0), .active = true };
                    }
                }
            }
        }

        // pickups
        for (int i=0;i<core.pickupCount;i++) if (core.pickups[i].active) {
            if (Vector3Distance(core.pickups[i].pos, core.player.cam.position) < 1.0f) {
                core.pickups[i].active = false;
                if (core.pickups[i].isHealth) core.player.health = (core.player.health+25>100)?100:core.player.health+25;
                else core.player.ammo += 10;
                PlaySound(g_assets.sfxPickup);
            }
        }

        if (g_assets.music.stream.buffer) UpdateMusicStream(g_assets.music);

        // damage flash timer
        if (core.damageFlash > 0.0f) core.damageFlash -= dt;
        if (core.damageFlash < 0.0f) core.damageFlash = 0.0f;

        // simple death handling: exit play mode
        if (core.player.health <= 0) {
            stop_play_mode();
        }
    }
}

void game_draw(const game_state_t* g) {
    (void)g;
    BeginMode3D(core.player.cam);
    // lighting tint fake
    world_draw(&core.world);

    // draw pickups
    for (int i=0;i<core.pickupCount;i++) if (core.pickups[i].active) {
        Color c = core.pickups[i].isHealth ? GREEN : BLUE;
        DrawCube(core.pickups[i].pos, 0.4f, 0.4f, 0.4f, c);
        DrawCubeWires(core.pickups[i].pos, 0.4f, 0.4f, 0.4f, BLACK);
    }

    enemies_draw(&core.enemies, core.player.cam);
    EndMode3D();

    int alive=0; for (int i=0;i<core.enemies.count;i++) if (core.enemies.data[i].state!=ENEMY_DEAD) alive++;
    hud_draw_2d(&core.hud, &core.player, alive);
    hud_draw_minimap(&core.hud, &core.world, &core.player, &core.enemies);

    // screen damage flash overlay
    if (core.damageFlash > 0.0f) {
        unsigned char a = (unsigned char)(200 * (core.damageFlash/0.2f));
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), (Color){255, 0, 0, a});
    }

    if (!core.playing) {
        const char *msg = (core.player.health<=0) ? "Moriste - F1 para reiniciar" : "F1 para Play (bloquea el mouse)";
        int w = MeasureText(msg, 20);
        DrawText(msg, GetScreenWidth()/2 - w/2, GetScreenHeight()/2-20, 20, RAYWHITE);
    }
}

void game_shutdown(game_state_t* g) {
    (void)g;
    hud_shutdown(&core.hud);
    world_unload(&core.world);
    assets_shutdown();
}