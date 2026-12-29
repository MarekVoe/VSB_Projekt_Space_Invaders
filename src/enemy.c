#include "../include/enemy.h"
#include <SDL2/SDL_assert.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_surface.h>
#include <math.h>

void enemy_init(EnemyManager *enemyManager, SDL_Renderer* renderer, size_t capacity) {
    enemyManager->enemies = (Enemy*)malloc(sizeof(Enemy) * capacity);
    enemyManager->size = 0;
    enemyManager->capacity = capacity;

    for (size_t i = 0; i < ENEMY_TYPE_COUNT; i++) {
        enemyManager->textures[i] = NULL;
    }
    enemyManager->textures[ENEMY_BASIC] = IMG_LoadTexture(renderer, "assets/images/T_EnemyShip_Basic.png");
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
    enemy->angle = 0.0f;
    enemy->radius = 30;
    enemyManager->size++;
    fprintf(stdout, "Enemy spawned at: [%.2f, %.2f] \n", enemy->position.x, enemy->position.y);
    return true;
}

void enemy_render(const EnemyManager *enemyManager, SDL_Renderer *renderer) {
    SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255);

    for (size_t i = 0; i < enemyManager->size; i++) {
        Enemy* enemy = &enemyManager->enemies[i];
        if (!enemy->active) {
            continue;
        }
       SDL_Rect dest = {
           (int)(enemy->position.x),
           (int)(enemy->position.y),
           enemy->size.x,
           enemy->size.y 
       };
       if (enemyManager->textures[enemy->type] != NULL) {
        SDL_RenderCopyEx(renderer, enemyManager->textures[enemy->type], NULL, &dest, enemy->angle, NULL, SDL_FLIP_NONE); 
       } else {
           SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
        SDL_RenderFillRect(renderer, &dest);
       }
    }
}

void enemy_update(EnemyManager *enemyManager, Vector2D target_pos, float deltaTime) {
    for (size_t i = 0; i < enemyManager->size; i++) {
        Enemy* enemy = &enemyManager->enemies[i];
        if (!enemy->active) {
            continue;
        }

        float dX = target_pos.x - enemy->position.x;
        float dY = target_pos.y - enemy->position.y;

        float distance = sqrtf(dX * dX + dY * dY);
        float offset = 200.0f;
        
        if (distance > 0.0f) {
            enemy->angle = atan2f(dY, dX) * (180.0f / M_PI) + 90.0f;
        }
        
        if (distance > offset) {
            enemy->position.x += (dX / distance) * enemy->speed * deltaTime;
            enemy->position.y += (dY / distance) * enemy->speed * deltaTime;
        }
    }
}

void enemy_free(EnemyManager* enemyManager) {
    free(enemyManager->enemies);
}
