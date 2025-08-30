#include "world.h"
#include "raymath.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

static void enemy_spawns_init(enemy_spawns_t *s) { s->data=NULL; s->count=0; s->capacity=0; }
static void enemy_spawns_push(enemy_spawns_t *s, Vector3 p) {
    if (s->count == s->capacity) {
        int nc = s->capacity ? s->capacity*2 : 8;
        s->data = (enemy_spawn_t*)realloc(s->data, sizeof(enemy_spawn_t)*nc);
        s->capacity = nc;
    }
    s->data[s->count++].pos = p;
}

bool world_load_from_ascii(const char *path, world_t *out, enemy_spawns_t *spawns) {
    memset(out, 0, sizeof(*out));
    enemy_spawns_init(spawns);

    FILE *f = fopen(path, "rb");
    if (!f) return false;

    // First pass: determine width/height
    char line[1024];
    int width = -1, height = 0;
    while (fgets(line, sizeof(line), f)) {
        int len = (int)strcspn(line, "\r\n");
        if (len == 0) continue;
        if (width < 0) width = len;
        if (len != width) { /* pad or ignore */ }
        height++;
    }
    if (width <= 0 || height <= 0) { fclose(f); return false; }
    fseek(f, 0, SEEK_SET);

    out->width = width; out->height = height;
    out->tiles = (char*)malloc(width*height);
    for (int y=0; y<height; ++y) {
        if (!fgets(line, sizeof(line), f)) break;
        int len = (int)strcspn(line, "\r\n");
        for (int x=0; x<width; ++x) {
            char c = (x < len) ? line[x] : '#';
            out->tiles[world_index(out,x,y)] = c;
            if (c == 'P') {
                out->playerSpawn = (Vector3){ (float)x + 0.5f, 0.0f, (float)y + 0.5f };
                out->tiles[world_index(out,x,y)] = '.'; // clear floor
            } else if (c == 'E') {
                enemy_spawns_push(spawns, (Vector3){ (float)x + 0.5f, 0.0f, (float)y + 0.5f });
                out->tiles[world_index(out,x,y)] = '.';
            }
        }
    }
    fclose(f);
    return true;
}

void world_unload(world_t *w) {
    if (w->tiles) free(w->tiles);
    memset(w, 0, sizeof(*w));
}

bool world_is_wall(const world_t *w, int x, int y) {
    if (x < 0 || y < 0 || x >= w->width || y >= w->height) return true; // treat out of bounds as wall
    char c = w->tiles[world_index(w,x,y)];
    return c == '#';
}

void world_draw(const world_t *w) {
    // Draw floor and ceiling as big quads, and walls as cubes per tile
    // Floor
    DrawPlane((Vector3){ w->width/2.0f, 0.0f, w->height/2.0f }, (Vector2){ (float)w->width, (float)w->height }, (Color){ 60, 60, 60, 255 });
    // Ceiling
    DrawPlane((Vector3){ w->width/2.0f, 3.0f, w->height/2.0f }, (Vector2){ (float)w->width, (float)w->height }, (Color){ 40, 40, 40, 255 });
    // Walls
    for (int y=0; y<w->height; ++y) {
        for (int x=0; x<w->width; ++x) {
            if (world_is_wall(w,x,y)) {
                Vector3 pos = { x+0.5f, 1.5f, y+0.5f };
                DrawCube(pos, 1.0f, 3.0f, 1.0f, (Color){ 120, 120, 120, 255 });
                DrawCubeWires(pos, 1.0f, 3.0f, 1.0f, (Color){ 0, 0, 0, 50 });
            }
        }
    }
}

static bool collide_point_wall(const world_t *w, Vector3 p) {
    int cx = (int)floorf(p.x);
    int cy = (int)floorf(p.z);
    return world_is_wall(w, cx, cy);
}

bool world_collide_capsule(const world_t *w, Vector3 prevPos, Vector3 *pos, float radius) {
    // simple 2D slide collision in XZ plane against grid walls
    bool collided = false;
    Vector3 newPos = *pos;

    // Resolve X
    Vector3 testX = { newPos.x, newPos.y, prevPos.z };
    if (collide_point_wall(w, (Vector3){ testX.x + (radius*(newPos.x>prevPos.x?1:-1)), testX.y, testX.z })) {
        newPos.x = prevPos.x; collided = true;
    }
    // Resolve Z
    Vector3 testZ = { prevPos.x, newPos.y, newPos.z };
    if (collide_point_wall(w, (Vector3){ testZ.x, testZ.y, testZ.z + (radius*(newPos.z>prevPos.z?1:-1)) })) {
        newPos.z = prevPos.z; collided = true;
    }
    *pos = newPos;
    return collided;
}
