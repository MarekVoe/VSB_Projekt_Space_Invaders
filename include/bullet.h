#ifndef BULLET_HEADER_H
#define BULLET_HEADER_H
#include <stdbool.h>
#include "vector2d.h"
#include <stddef.h>
#include <SDL2/SDL.h>

// Unreal Engine taught me this shi
typedef enum {
    INSTIGATOR_ENEMY,
    INSTIGATOR_PLAYER
} Instigator;

typedef struct {
    Vector2D position;
    Vector2D velocity;
    float speed;
    float angle;
    bool active;
    int damage;
    int radius;
    Instigator instigator;
} Projectile;

typedef struct {
    Projectile* projectiles;
    size_t size;
    size_t capacity;
} ProjectileManager;

void bullet_init(ProjectileManager* projectileManager, size_t capacity);
void bullet_free(ProjectileManager* projectileManager);
void bullet_spawn(ProjectileManager* projectileManager, Vector2D pos, float speed, float angle, int damage, Instigator instigator);
void bullet_update(ProjectileManager* projectileManager, float deltaTime, int screen_w, int screen_h);
void bullet_render(const ProjectileManager* projectileManager, SDL_Renderer* renderer);

#endif
