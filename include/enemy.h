#ifndef ENEMY_HEADER_H
#define ENEMY_HEADER_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include "../include/vector2d.h"
#include "../include/bullet.h"

typedef enum {
    ENEMY_BASIC,
    ENEMY_TYPE_COUNT
} EnemyType;

typedef struct {
    EnemyType type;
    Vector2D position;
    Vector2D velocity;
    Vector2D size;
    float speed;
    float angle; 
    float shoot_timer;
    float shoot_cooldown;
    int hp;
    int radius; // Pro kolize
    bool active;
    float hit_timer;
} Enemy;

typedef struct {
    Enemy* enemies;
    size_t size;
    size_t capacity;
    SDL_Texture* textures[ENEMY_TYPE_COUNT];
    float spawn_timer;
    float spawn_interval;
} EnemyManager;

void enemy_init(EnemyManager* enemyManager, SDL_Renderer* renderer, size_t capacity);
void enemy_free(EnemyManager* enemyManager);
bool enemy_spawn(EnemyManager* enemyManager, Vector2D pos, float speed, int hp);
void enemy_update(EnemyManager* enemyManager, ProjectileManager* projectileManager, Vector2D target_pos, float deltaTime);
void enemy_render(const EnemyManager* enemyManager, SDL_Renderer* renderer);

#endif
