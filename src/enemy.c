#include "../include/enemy.h"
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_surface.h>

void enemy_init(Enemy *enemy, SDL_Renderer *renderer, const float start_x, const float start_y) {
    enemy->position.x = start_x;
    enemy->position.y = start_y;
    enemy->texture = NULL;
    enemy->speed = 300.0f;
    enemy->size.x = 64;
    enemy->size.y = 64;

    SDL_Surface* surface = IMG_Load("assets/images/T_EnemyShip_Basic.png");
    if (surface == NULL) {
        fprintf(stderr, "Nepodarilo se nacist texturu pro lod nepritele: IMG_Load Error: %s! \n", IMG_GetError());
    } else {
        enemy->texture = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }

}
