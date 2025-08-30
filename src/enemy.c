#include "enemy.h"
#include "world.h"
#include "config.h"
#include "assets.h"
#include "raymath.h"
#include <stdlib.h>

void enemies_init(enemy_list_t *list) { list->data=NULL; list->count=0; list->capacity=0; }

static void enemies_push(enemy_list_t *l, enemy_t e) {
    if (l->count == l->capacity) {
        int nc = l->capacity ? l->capacity*2 : 8;
        l->data = (enemy_t*)realloc(l->data, sizeof(enemy_t)*nc);
        l->capacity = nc;
    }
    l->data[l->count++] = e;
}

void enemies_spawn_from(const world_t *w, const enemy_spawns_t *spawns, enemy_list_t *list) {
    (void)w;
    for (int i=0;i<spawns->count;i++) {
        enemy_t e = {0};
        e.pos = Vector3Add(spawns->data[i].pos, (Vector3){0, CFG_PLAYER_HEIGHT, 0});
        e.patrolA = e.pos;
        e.patrolB = Vector3Add(e.pos, (Vector3){ 2.0f, 0, 0});
        e.toB = true;
        e.health = 30;
        e.state = ENEMY_PATROL;
        e.size = 1.2f;
        enemies_push(list, e);
    }
}

static bool has_los(const world_t *w, Vector3 a, Vector3 b) {
    // simple DDA stepping in grid to check walls
    Vector3 dir = Vector3Normalize(Vector3Subtract(b,a));
    float maxDist = Vector3Distance(a,b);
    Vector3 p = a;
    float step = 0.1f;
    for (float t=0; t<maxDist; t+=step) {
        p = Vector3Add(a, Vector3Scale(dir, t));
        int cx = (int)floorf(p.x);
        int cy = (int)floorf(p.z);
        if (world_is_wall(w, cx, cy)) return false;
    }
    return true;
}

void enemies_update(enemy_list_t *list, const world_t *w, Vector3 playerPos, float dt) {
    for (int i=0;i<list->count;i++) {
        enemy_t *e = &list->data[i];
        if (e->state == ENEMY_DEAD) continue;

        Vector3 target = e->toB ? e->patrolB : e->patrolA;
        float speed = CFG_ENEMY_SPEED_PATROL;
        float distPlayer = Vector3Distance(e->pos, playerPos);
        if (distPlayer < CFG_ENEMY_DETECT_RADIUS && has_los(w, e->pos, playerPos)) {
            e->state = ENEMY_CHASE;
            target = playerPos;
            speed = CFG_ENEMY_SPEED_CHASE;
        } else if (e->state == ENEMY_CHASE && distPlayer >= CFG_ENEMY_DETECT_RADIUS*1.2f) {
            e->state = ENEMY_PATROL;
        }

        Vector3 dir = Vector3Subtract(target, e->pos);
        if (Vector3Length(dir) > 0.05f) {
            dir = Vector3Normalize(dir);
            e->pos = Vector3Add(e->pos, Vector3Scale(dir, speed*dt));
        } else if (e->state == ENEMY_PATROL) {
            e->toB = !e->toB;
        }

        if (e->attackCooldown > 0) e->attackCooldown -= dt;
    }
}

void enemies_draw(const enemy_list_t *list, Camera3D cam) {
    for (int i=0;i<list->count;i++) {
        const enemy_t *e = &list->data[i];
        if (e->state == ENEMY_DEAD) continue;
        DrawBillboard(cam, g_assets.texEnemy, e->pos, e->size, WHITE);
    }
}

int enemies_ray_hit(enemy_list_t *list, Vector3 rayOrigin, Vector3 rayDir, float range, Vector3 *hitPos) {
    int bestIdx = -1; float bestT = range;
    for (int i=0;i<list->count;i++) {
        enemy_t *e = &list->data[i];
        if (e->state == ENEMY_DEAD) continue;
        // sphere hit
        Vector3 oc = Vector3Subtract(rayOrigin, e->pos);
        float b = Vector3DotProduct(oc, rayDir);
        float c = Vector3DotProduct(oc, oc) - (e->size*0.6f)*(e->size*0.6f);
        float h = b*b - c;
        if (h < 0) continue;
        h = sqrtf(h);
        float t = -b - h;
        if (t > 0 && t < bestT) { bestT = t; bestIdx = i; }
    }
    if (bestIdx >= 0 && hitPos) *hitPos = Vector3Add(rayOrigin, Vector3Scale(rayDir, bestT));
    return bestIdx;
}
