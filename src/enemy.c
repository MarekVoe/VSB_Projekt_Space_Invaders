#include "../include/enemy.h"
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_surface.h>

void enemy_init(Enemy *enemy, SDL_Texture* texture, const float start_x, const float start_y) {
    enemy->position.x = start_x;
    enemy->position.y = start_y;
    enemy->texture = texture;
    enemy->speed = 300.0f;
    enemy->size.x = 64;
    enemy->size.y = 64;
    enemy->fire_timer = 2.2f;
}
