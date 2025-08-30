#include "assets.h"
#include "config.h"
#include <string.h>
#include <math.h>

assets_t g_assets;

static Image make_checker_image(Color a, Color b, int w, int h, int tile) {
    Image img = GenImageColor(w, h, a);
    for (int y=0;y<h;y++) for (int x=0;x<w;x++) {
        bool alt = ((x/tile)+(y/tile)) & 1;
        if (alt) ImageDrawPixel(&img, x, y, b);
    }
    return img;
}

static Texture2D make_placeholder_tex(Color a, Color b) {
    Image img = make_checker_image(a, b, 128, 128, 16);
    Texture2D t = LoadTextureFromImage(img);
    UnloadImage(img);
    return t;
}

void assets_init(void) {
    InitAudioDevice();
    SetMasterVolume(CFG_MASTER_VOLUME);
    g_assets.texWall = make_placeholder_tex((Color){90,90,120,255}, (Color){110,110,150,255});
    g_assets.texEnemy = make_placeholder_tex((Color){150,40,40,255}, (Color){200,60,60,255});
    g_assets.texPickupHealth = make_placeholder_tex((Color){40,150,40,255}, (Color){60,200,60,255});
    g_assets.texPickupAmmo = make_placeholder_tex((Color){40,40,150,255}, (Color){60,60,200,255});

    // Try to load optional files from assets/; if missing, create dummy sounds/music
    if (FileExists("assets/shoot.wav")) g_assets.sfxShoot = LoadSound("assets/shoot.wav");
    else {
        int sampleRate=22050, frames=(int)(0.06f*sampleRate);
        short *data = MemAlloc(frames*sizeof(short));
        for (int i=0;i<frames;i++){ float t=i/(float)sampleRate; float s = (fmodf(t*440.0f,1.0f)<0.5f?1.0f:-1.0f); data[i]=(short)(s*16000); }
        Wave w = { .frameCount=(unsigned int)frames, .sampleRate=sampleRate, .sampleSize=16, .channels=1, .data=data };
        g_assets.sfxShoot = LoadSoundFromWave(w); UnloadWave(w);
    }
    if (FileExists("assets/hit.wav")) g_assets.sfxHit = LoadSound("assets/hit.wav");
    else {
        int sampleRate=22050, frames=(int)(0.05f*sampleRate);
        short *data = MemAlloc(frames*sizeof(short));
        for (int i=0;i<frames;i++){ float t=i/(float)sampleRate; float s = sinf(t*2*PI*220.0f); data[i]=(short)(s*20000); }
        Wave w = { .frameCount=(unsigned int)frames, .sampleRate=sampleRate, .sampleSize=16, .channels=1, .data=data };
        g_assets.sfxHit = LoadSoundFromWave(w); UnloadWave(w);
    }
    if (FileExists("assets/enemy_die.wav")) g_assets.sfxEnemyDie = LoadSound("assets/enemy_die.wav");
    else {
        int sampleRate=22050, frames=(int)(0.12f*sampleRate);
        short *data = MemAlloc(frames*sizeof(short));
        unsigned int seed=1234567; for (int i=0;i<frames;i++){ seed=seed*1103515245+12345; short v=(short)((seed>>16)&0xFFFF); data[i]=v-32768; }
        Wave w = { .frameCount=(unsigned int)frames, .sampleRate=sampleRate, .sampleSize=16, .channels=1, .data=data };
        g_assets.sfxEnemyDie = LoadSoundFromWave(w); UnloadWave(w);
    }
    if (FileExists("assets/pickup.wav")) g_assets.sfxPickup = LoadSound("assets/pickup.wav");
    else {
        int sampleRate=22050, frames=(int)(0.07f*sampleRate);
        short *data = MemAlloc(frames*sizeof(short));
        for (int i=0;i<frames;i++){ float t=i/(float)sampleRate; float s = sinf(t*2*PI*(600.0f+300.0f*t)); data[i]=(short)(s*15000); }
        Wave w = { .frameCount=(unsigned int)frames, .sampleRate=sampleRate, .sampleSize=16, .channels=1, .data=data };
        g_assets.sfxPickup = LoadSoundFromWave(w); UnloadWave(w);
    }

    if (FileExists("assets/music.ogg")) { g_assets.music = LoadMusicStream("assets/music.ogg"); } else { g_assets.music.stream.buffer = NULL; }
    if (g_assets.music.stream.buffer) { SetMusicVolume(g_assets.music, CFG_MUSIC_VOLUME); PlayMusicStream(g_assets.music); }

    g_assets.font = GetFontDefault();
}

void assets_shutdown(void) {
    if (g_assets.music.stream.buffer) { StopMusicStream(g_assets.music); UnloadMusicStream(g_assets.music); }
    UnloadSound(g_assets.sfxPickup);
    UnloadSound(g_assets.sfxEnemyDie);
    UnloadSound(g_assets.sfxHit);
    UnloadSound(g_assets.sfxShoot);
    UnloadTexture(g_assets.texPickupAmmo);
    UnloadTexture(g_assets.texPickupHealth);
    UnloadTexture(g_assets.texEnemy);
    UnloadTexture(g_assets.texWall);
    CloseAudioDevice();
}
