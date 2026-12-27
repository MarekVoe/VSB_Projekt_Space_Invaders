#ifndef ENEMY_HEADER_H
#define ENEMY_HEADER_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include "../include/vector2d.h"

typedef struct {
    Vector2D position;
    Vector2D size;
    SDL_Texture* texture;
} Enemy;

#endif
