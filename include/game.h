#ifndef GAME_HEADER_H
#define GAME_HEADER_H
#include <SDL2/SDL.h>
#include <stdbool.h>

#include "player.h"
#include "bullet.h"
#include "enemy.h"
#include "collision.h"
#include "audio.h"
#include "ui.h"
#include "upgrade.h"
#include "terry_davis.h"

#define DEBUG 0

#define SCREEN_W 1280
#define SCREEN_H 720

typedef enum {
    STATE_MENU,
    STATE_GAME,
    STATE_GAME_OVER,
    STATE_PAUSE,
    STATE_UPGRADE
} GameState;

typedef struct {
    SDL_Window *window;
    SDL_Renderer *renderer;
    bool running;
    SDL_Event event;
    Player player;
    GameState gameState;
    ProjectileManager projectileManager;
    bool started;
    float start_timer;
    EnemyManager enemyManager;
    AudioManager audioManager;
    float elapsed_time;
    UpgradeManager upgradeManager;
    Terry terry;
} Game;

bool sdl_init(Game* game);
void loop(Game* game);
void game_reset(Game* game);

#endif
