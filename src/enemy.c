#include "../include/enemy.h"
#include "bullet.h"
#include "vector2d.h"
#include <SDL2/SDL_assert.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_surface.h>
#include <math.h>

void enemy_init(EnemyManager *enemyManager, SDL_Renderer* renderer, size_t capacity) {
    enemyManager->enemies = (Enemy*)malloc(sizeof(Enemy) * capacity);
    enemyManager->size = 0;
    enemyManager->capacity = capacity;
    enemyManager->spawn_timer = 0.0f;
    enemyManager->spawn_interval = 1.5f;

    for (size_t i = 0; i < ENEMY_TYPE_COUNT; i++) {
        enemyManager->textures[i] = NULL;
    }
    enemyManager->textures[ENEMY_BASIC] = IMG_LoadTexture(renderer, "assets/images/T_EnemyShip_Basic.png");
}

static Vector2D get_random_spawn_pos(int screen_w, int screen_h, float margin) {
    int edge = rand() % 4;
    Vector2D pos = {0};

    switch(edge) {
        case 0: // horni cast obrazovky
            pos.x = (float)(rand() % screen_w);
            pos.y = -margin;
            break;

        case 1: // spdoni cast obrazovky
            pos.x = (float)(rand() % screen_w);
            pos.y = screen_h + margin;
            break;

        case 2: // leva cast
            pos.x = -margin;
            pos.y = (float)(rand() % screen_h);
            break;

        case 3: // prava cast
            pos.x = screen_w + margin;
            pos.y = (float)(rand() % screen_h);
            break;
    }
    return pos;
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
    enemy->shoot_timer = 0.0f;
    enemy->shoot_cooldown = 1.5f;
    enemy->type = ENEMY_BASIC;
    enemy->angle = 0.0f;
    enemy->radius = 30;
    enemy->hit_timer = 0.0f;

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
           SDL_Texture* enemyTexture = enemyManager->textures[enemy->type];

           if (enemy->hit_timer > 0.0f) {
            SDL_SetTextureColorMod(enemyTexture, 255, 60, 60);
           } else {
            SDL_SetTextureColorMod(enemyTexture, 255, 255, 255);
           }
           SDL_RenderCopyEx(renderer, enemyTexture, NULL, &dest, enemy->angle, NULL, SDL_FLIP_NONE); 
       } else {
           SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
           SDL_RenderFillRect(renderer, &dest);
       }
    }
}

void enemy_update(EnemyManager *enemyManager, ProjectileManager* projectileManager, Vector2D target_pos, float deltaTime) {
    enemyManager->spawn_timer += deltaTime;
    if (enemyManager->spawn_timer >= enemyManager->spawn_interval) {
        enemyManager->spawn_timer -= enemyManager->spawn_interval;

        Vector2D spawn_pos = get_random_spawn_pos(1280, 720, 50.0f);
        enemy_spawn(enemyManager, spawn_pos, 100.0f, 3);
    }


    for (size_t i = 0; i < enemyManager->size;) {
        Enemy* enemy = &enemyManager->enemies[i];
        if (!enemy->active) {
            enemyManager->enemies[i] = enemyManager->enemies[enemyManager->size - 1];
            enemyManager->size--;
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

        if (enemy->hit_timer > 0.0f) {
            enemy->hit_timer -= deltaTime;
            if (enemy->hit_timer < 0.0f) {
                enemy->hit_timer = 0.0f;
            }
        }

        enemy->shoot_timer += deltaTime;
        if (enemy->shoot_timer >= enemy->shoot_cooldown) {
            enemy->shoot_timer = 0.0f;

            float angle_rad = atan2f(dY, dX);
            Vector2D enemy_center = {
                enemy->position.x + enemy->size.x * 0.5f,
                enemy->position.y + enemy->size.y * 0.5f
            };

            bullet_spawn(projectileManager, enemy_center, 300.0f, angle_rad, 1, INSTIGATOR_ENEMY);
        }
        i++;
    }
}

void enemy_free(EnemyManager* enemyManager) {
    free(enemyManager->enemies);
}
