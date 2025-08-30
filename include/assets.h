#ifndef ASSETS_H
#define ASSETS_H

#include "raylib.h"

typedef struct {
    Texture2D texWall;
    Texture2D texEnemy;
    Texture2D texPickupHealth;
    Texture2D texPickupAmmo;
    Sound sfxShoot;
    Sound sfxHit;
    Sound sfxEnemyDie;
    Sound sfxPickup;
    Music music;
    Font font;
} assets_t;

extern assets_t g_assets;

void assets_init(void);
void assets_shutdown(void);

#endif // ASSETS_H
