#ifndef GAME_HEADER_H
#define GAME_HEADER_H
#include <SDL2/SDL.h>
#include <stdbool.h>
#include "../include/player.h"
#include "../include/bullet.h"
#include "../include/menu.h"
#include "../include/enemy.h"
#include "collision.h"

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
} Game;

bool sdl_init(Game* game);
void loop(Game* game);

#endif
