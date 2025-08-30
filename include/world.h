#ifndef WORLD_H
#define WORLD_H

#include "raylib.h"
#include <stdbool.h>

typedef struct {
    int width, height;
    char *tiles; // width*height
    Vector3 playerSpawn; // from 'P'
} world_t;

// Enemigo spawn info
typedef struct {
    Vector3 pos;
} enemy_spawn_t;

typedef struct {
    enemy_spawn_t *data;
    int count;
    int capacity;
} enemy_spawns_t;

bool world_load_from_ascii(const char *path, world_t *out, enemy_spawns_t *spawns);
void world_unload(world_t *w);

// Query
static inline int world_index(const world_t *w, int x, int y) { return y * w->width + x; }
bool world_is_wall(const world_t *w, int x, int y);

// Render helpers
void world_draw(const world_t *w);

// Collision helpers
bool world_collide_capsule(const world_t *w, Vector3 prevPos, Vector3 *pos, float radius);

#endif // WORLD_H
