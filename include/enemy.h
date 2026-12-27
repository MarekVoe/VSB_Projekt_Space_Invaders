#ifndef ENEMY_HEADER_H
#define ENEMY_HEADER_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include "../include/vector2d.h"
#include "../include/bullet.h"

typedef struct {
    Vector2D position;
    Vector2D size;
    Vector2D cursor;
    float speed;
    float angle;
    SDL_Texture* texture;
} Enemy;

void enemy_init(Enemy* enemy, SDL_Renderer* renderer, const float start_x, const float start_y);
void enemy_update(Enemy* enemy, float deltaTime);
void enemy_render(Enemy* enemy, SDL_Renderer* renderer);
void enemy_destroy(Enemy* enemy);
void shoot_bullet(Enemy* enemy);

#endif
