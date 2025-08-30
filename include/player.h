#ifndef PLAYER_H
#define PLAYER_H

#include "raylib.h"
#include "world.h"
#include <stdbool.h>

typedef struct {
    Camera3D cam;
    Vector3 velocity;
    int health;
    int ammo;
    float fireCooldown;
    bool wantShoot;
    bool grounded;
    float yaw, pitch;
} player_t;

void player_init(player_t *p, Vector3 spawn);
void player_update(player_t *p, world_t *w, float dt);
void player_apply_mouse(player_t *p);

// Returns hit position and if hit an enemy index (-1 if none)
bool player_hitscan(player_t *p, float range, Vector3 *hitPos, int *hitEnemyIdx);

#endif // PLAYER_H
