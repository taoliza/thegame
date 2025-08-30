#ifndef CONFIG_H
#define CONFIG_H

// Configuración general del juego (MVP)

// Ventana
#define CFG_WINDOW_WIDTH   1280
#define CFG_WINDOW_HEIGHT  720
#define CFG_WINDOW_TITLE   "Raylib DOOM-like MVP"

// Cámara / jugador
#define CFG_PLAYER_HEIGHT   1.8f
#define CFG_PLAYER_RADIUS   0.3f
#define CFG_PLAYER_SPEED    3.5f
#define CFG_PLAYER_SPRINT   6.0f
#define CFG_PLAYER_JUMP     4.5f
#define CFG_GRAVITY         9.8f
#define CFG_MOUSE_SENS      0.12f
#define CFG_FOV_Y           75.0f

// Combate
#define CFG_MAX_AMMO        50
#define CFG_START_AMMO      20
#define CFG_START_HEALTH    100
#define CFG_ENEMY_DAMAGE    10
#define CFG_FIRE_COOLDOWN_S 0.18f
#define CFG_HITSCAN_RANGE   50.0f

// IA
#define CFG_ENEMY_SPEED_PATROL  1.5f
#define CFG_ENEMY_SPEED_CHASE   2.4f
#define CFG_ENEMY_DETECT_RADIUS 8.0f
#define CFG_ENEMY_ATTACK_RANGE  1.2f
#define CFG_ENEMY_ATTACK_COOLDOWN 1.0f

// Minimap
#define CFG_MINIMAP_SCALE 6

// Audio
#define CFG_MASTER_VOLUME  0.6f
#define CFG_SFX_VOLUME     0.8f
#define CFG_MUSIC_VOLUME   0.4f

#endif // CONFIG_H
