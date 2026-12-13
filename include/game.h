#ifndef GAME_HEADER_H
#define GAME_HEADER_H
#define DEBUG true
#include <SDL2/SDL.h>
#include <stdbool.h>
#include "../include/player.h"

#define DEBUG 0

typedef enum {
    MENU,
    GAME,
    GAME_OVER
} GameState;

typedef struct {
    SDL_Window *window;
    SDL_Renderer *renderer;
    bool running;
    SDL_Event event;
    Player player;
    GameState gameState;
} Game;

bool sdl_init(Game* game);
void loop(Game* game);

#endif