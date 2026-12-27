#include "../include/bullet.h"
#include <stdlib.h>
#include <stdio.h>

void bullet_init(ProjectileManager* projectileManager, size_t capacity) {
    projectileManager->projectiles = (Projectile*) malloc(sizeof(Projectile) * capacity);
    projectileManager->size = 0;
    projectileManager->capacity = capacity;
}

void bullet_spawn(ProjectileManager *projectileManager, Vector2D pos, float speed, float angle, int damage) {
    printf("test");
}
