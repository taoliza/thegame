#ifndef ENEMY_H
#define ENEMY_H

#include "raylib.h"
#include "world.h"
#include <stdbool.h>

typedef enum { ENEMY_PATROL, ENEMY_CHASE, ENEMY_DEAD } enemy_state_e;

typedef struct {
    Vector3 pos;
    Vector3 patrolA, patrolB;
    bool toB;
    int health;
    float attackCooldown;
    enemy_state_e state;
    // billboard sprite size
    float size;
} enemy_t;

typedef struct {
    enemy_t *data;
    int count;
    int capacity;
} enemy_list_t;

void enemies_init(enemy_list_t *list);
void enemies_spawn_from(const world_t *w, const enemy_spawns_t *spawns, enemy_list_t *list);
void enemies_update(enemy_list_t *list, const world_t *w, Vector3 playerPos, float dt);
void enemies_draw(const enemy_list_t *list, Camera3D cam);
int  enemies_ray_hit(enemy_list_t *list, Vector3 rayOrigin, Vector3 rayDir, float range, Vector3 *hitPos);

#endif // ENEMY_H
