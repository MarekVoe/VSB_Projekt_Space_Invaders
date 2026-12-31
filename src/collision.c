#include "../include/collision.h"
#include "audio.h"
#include "vector2d.h"

bool collision_circle_circle(Vector2D pos_one, float radius_one, Vector2D pos_two, float radius_two) {
    float dX = pos_one.x - pos_two.x;
    float dY = pos_one.y - pos_two.y;

    float distance = sqrtf(dX * dX + dY * dY);
    float radius_sum = radius_one + radius_two;

    if (distance <= radius_sum) {
        return true;
    } else {
        return false;
    }
}

bool collision_projectile_enemy(Projectile *projectile, Enemy *enemy) {
    if (!projectile->active) {
        return false;
    }

    if (!enemy->active) {
        return false;
    }

    Vector2D enemy_center = {
        enemy->position.x + enemy->size.x * 0.5f,
        enemy->position.y + enemy->size.y * 0.5f
    };

    return collision_circle_circle(projectile->position, projectile->radius, enemy_center, enemy->radius);
}

int collision_update(AudioManager* audioManager, ProjectileManager* projectileManager, EnemyManager* enemyManager, Player* player) {
    int score_gained = 0;

    for (size_t i = 0; i < projectileManager->size; i++) { 
           Projectile* projectile = &projectileManager->projectiles[i];
            if (!projectile->active) {
                projectileManager->projectiles[i] = projectileManager->projectiles[projectileManager->size - 1];
                projectileManager->size--;
                continue;
            }
            
            if (projectile->instigator == INSTIGATOR_PLAYER) {
            for (size_t j = 0; j < enemyManager->size; j++) {
                Enemy* enemy = &enemyManager->enemies[j];
                if (collision_projectile_enemy(projectile, enemy)) {
                #if DEBUG == 1
                    printf("KOLIZE [%zu]: pos=(%.1f, %.1f) vel=(%.1f, %.1f)\n",
                            i, projectile->position.x, projectile->position.y,
                            projectile->velocity.x, projectile->velocity.y);
                #endif

                projectile->active = false;
                enemy->hit_timer = 0.1f;
                enemy->hp -= projectile->damage;
                audio_play_sound(audioManager, SOUND_HIT);

                if (enemy->hp <= 0) {
                    enemy->active = false;
                    score_gained += 50;
                }
                break;
                }
            }
        } else if (projectile->instigator == INSTIGATOR_ENEMY) {
            Vector2D player_center = {
                player->position.x + player->size.x * 0.5f,
                player->position.y + player->size.y * 0.5f
            };
            float player_radius = player->size.x * 0.4f;


            // POUZE ODRAZI POKUD TO TREFI PRIMO STIT, NEMUZE TO BYT ZASE UPLNE OP XDDD, jako premyslel jsem nad tim ze by se daly stackovat
            // ale idk no
            if (player->has_compiler_shield) {
                float radius = 60.0f;
                Vector2D shield_pos = {
                    player_center.x + cosf(player->shield_angle) * radius,
                    player_center.y + sinf(player->shield_angle) * radius
                };
            if (collision_circle_circle(projectile->position, projectile->radius, shield_pos, 32.0f)) {
                    projectile->velocity.x = -projectile->velocity.x;
                    projectile->velocity.y = -projectile->velocity.y;
                    projectile->instigator = INSTIGATOR_PLAYER;
                    continue;
                    }
            }

            if (collision_circle_circle(projectile->position, projectile->radius, player_center, player_radius)) {
                projectile->active = false;
                player->health -= projectile->damage;
                audio_play_sound(audioManager, SOUND_HIT);
            }
        }
    }
    return score_gained;
}

