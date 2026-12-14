#ifndef BULLET_HEADER_H
#define BULLET_HEADER_H
#include <stdbool.h>
#include "../include/Vector2D.h"

typedef struct {
    Vector2D position;
    Vector2D velocity;
    float speed;
    float angle;
    bool active;
    int damage;
} Projectile;

typedef struct {
    Projectile* projectiles;
    size_t size;
    size_t capacity;
} ProjectileManager;

void init();

#endif