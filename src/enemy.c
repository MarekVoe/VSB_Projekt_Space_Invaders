#include "../include/enemy.h"
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_surface.h>

void enemy_init(EnemyManager *enemyManager, SDL_Renderer *renderer, size_t capacity) {
    enemyManager->enemies = (Enemy*)malloc(sizeof(Enemy) * capacity);
    enemyManager->size = 0;
    enemyManager->capacity = capacity;
}

bool enemy_spawn(EnemyManager *enemyManager, Vector2D pos, float speed, int hp) {
    if (enemyManager->size >= enemyManager->capacity) {
        size_t new_cap = enemyManager->capacity * 2;
        Enemy* temp = realloc(enemyManager->enemies, new_cap * sizeof(Enemy));
        if (temp == NULL) {
            fprintf(stderr, "Nepodarilo se realokovat pole pro nepratele !\n");
            return false;
        }

        enemyManager->enemies = temp;
        enemyManager->capacity = new_cap;
    }

    Enemy* enemy = &enemyManager->enemies[enemyManager->size];
    enemy->size.x = 64;
    enemy->size.y = 64;
    enemy->active = true;
    enemy->hp = hp;
    enemy->speed = speed;
    enemy->position = pos;
    enemy->fire_timer = 2.0f;
    enemy->type = ENEMY_BASIC;
    return true;
}

void enemy_render(const EnemyManager *enemyManager, SDL_Renderer *renderer) {
    
}
