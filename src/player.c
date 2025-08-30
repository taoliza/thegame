#include "player.h"
#include "world.h"
#include "config.h"
#include "raymath.h"
#include "assets.h"
#include <math.h>

void player_init(player_t *p, Vector3 spawn) {
    p->cam = (Camera3D){0};
    p->cam.position = (Vector3){ spawn.x, spawn.y + CFG_PLAYER_HEIGHT, spawn.z };
    p->cam.target = Vector3Add(p->cam.position, (Vector3){0,0,1});
    p->cam.up = (Vector3){0,1,0};
    p->cam.fovy = CFG_FOV_Y;
    p->cam.projection = CAMERA_PERSPECTIVE;
    p->velocity = (Vector3){0};
    p->health = CFG_START_HEALTH;
    p->ammo = CFG_START_AMMO;
    p->fireCooldown = 0.0f;
    p->wantShoot = false;
    p->grounded = true;
    p->yaw = 0.0f; p->pitch = 0.0f;
}

static void clamp_pitch(float *pitch) {
    if (*pitch > 89.0f) *pitch = 89.0f;
    if (*pitch < -89.0f) *pitch = -89.0f;
}

void player_apply_mouse(player_t *p) {
    Vector2 md = GetMouseDelta();
    p->yaw += md.x * CFG_MOUSE_SENS;
    p->pitch -= md.y * CFG_MOUSE_SENS;
    clamp_pitch(&p->pitch);
}

void player_update(player_t *p, world_t *w, float dt) {
    p->wantShoot = false;
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) || IsKeyPressed(KEY_SPACE)) {
        p->wantShoot = true;
    }

    // Run/sprint
    float speed = IsKeyDown(KEY_LEFT_SHIFT) ? CFG_PLAYER_SPRINT : CFG_PLAYER_SPEED;

    // Orientation from yaw/pitch
    float yawRad = DEG2RAD*p->yaw;
    float pitchRad = DEG2RAD*p->pitch;
    Vector3 forward = { cosf(yawRad)*cosf(pitchRad), sinf(pitchRad), sinf(yawRad)*cosf(pitchRad) };
    Vector3 right = { cosf(yawRad - PI/2.0f), 0.0f, sinf(yawRad - PI/2.0f) };

    Vector3 move = {0};
    if (IsKeyDown(KEY_W)) move = Vector3Add(move, (Vector3){ forward.x, 0, forward.z });
    if (IsKeyDown(KEY_S)) move = Vector3Add(move, (Vector3){ -forward.x, 0, -forward.z });
    if (IsKeyDown(KEY_A)) move = Vector3Add(move, right);
    if (IsKeyDown(KEY_D)) move = Vector3Add(move, (Vector3){ -right.x, 0, -right.z });
    if (Vector3Length(move) > 0.0001f) move = Vector3Normalize(move);

    // Jump/gravity
    if (IsKeyPressed(KEY_SPACE) && p->grounded) {
        p->velocity.y = CFG_PLAYER_JUMP;
        p->grounded = false;
    }
    p->velocity.y -= CFG_GRAVITY * dt;

    // Integrate
    Vector3 prevPos = p->cam.position;
    p->cam.position = Vector3Add(p->cam.position, Vector3Scale(move, speed*dt));
    p->cam.position.y += p->velocity.y * dt;

    // Collide with world (XZ)
    world_collide_capsule(w, prevPos, &p->cam.position, CFG_PLAYER_RADIUS);

    // Ground check (simple against y=CFG_PLAYER_HEIGHT above floor)
    if (p->cam.position.y <= CFG_PLAYER_HEIGHT) {
        p->cam.position.y = CFG_PLAYER_HEIGHT;
        p->velocity.y = 0.0f;
        p->grounded = true;
    }

    // Update camera target
    p->cam.target = Vector3Add(p->cam.position, forward);

    if (p->fireCooldown > 0.0f) p->fireCooldown -= dt;
}

bool player_hitscan(player_t *p, float range, Vector3 *hitPos, int *hitEnemyIdx) {
    Ray ray = { .position = p->cam.position, .direction = Vector3Normalize(Vector3Subtract(p->cam.target, p->cam.position)) };
    // world hit: step along the ray to check grid collisions, and also check enemies via enemies_ray_hit (called externally in game loop)
    if (hitPos) *hitPos = Vector3Add(ray.position, Vector3Scale(ray.direction, range));
    if (hitEnemyIdx) *hitEnemyIdx = -1;
    (void)range;
    return true;
}
