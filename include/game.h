#ifndef GAME_HEADER_H
#define GAME_HEADER_H
#include <SDL2/SDL.h>
#include <stdbool.h>
#include "player.h"
#include "bullet.h"
#include "menu.h"
#include "enemy.h"
#include "collision.h"
#include "audio.h"

#define DEBUG 0

typedef enum {
    STATE_MENU,
    STATE_GAME,
    STATE_PAUSE
} GameState;

typedef struct {
    SDL_Window *window;
    SDL_Renderer *renderer;
    bool running;
    SDL_Event event;
    Player player;
    GameState gameState;
    ProjectileManager projectileManager;
    Menu menu;
    bool started;
    float start_timer;
    EnemyManager enemyManager;
    AudioManager audioManager;
} Game;

bool sdl_init(Game* game);
void loop(Game* game);

#endif
