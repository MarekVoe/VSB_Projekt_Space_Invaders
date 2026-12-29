#ifndef COLLISION_HEADER_H
#define COLLISION_HEADER_H
    
#include "vector2d.h"
#include <stdbool.h>
#include "enemy.h"
#include "bullet.h"
#include <stdio.h>

bool collision_projectile_enemy(Projectile* projectile, Enemy* enemy);
bool collision_circle_circle(Vector2D pos_one, float radius_one, Vector2D pos_two, float radius_two);
void collision_update(ProjectileManager* projectileManager, EnemyManager* enemyManager);

#endif
