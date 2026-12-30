#include "../include/bullet.h"
#include "SDL_render.h"
#include <stdlib.h>
#include <stdio.h>


void bullet_init(ProjectileManager* projectileManager, size_t capacity) {
    projectileManager->projectiles = (Projectile*) malloc(sizeof(Projectile) * capacity);
    projectileManager->size = 0;
    projectileManager->capacity = capacity;
}

void bullet_spawn(ProjectileManager *projectileManager, Vector2D pos, float speed, float angle, int damage, Instigator instigator) {
    // HODINU JSEM NAD TIMHLE SEDEL, PROTOZE MI TO EXTREMNE LAGOVALO PO CHVILCE STRILENI. JENOM ABYCH ZJISTIL, ZE TO POROVNAVANI MAM OTOCENY...
    // Zacinam se citit jako R* devs, kdyz psali nonsense commenty do kodu
    if (projectileManager->size >= projectileManager->capacity) {
        size_t new_cap = projectileManager->capacity * 2;
        Projectile* temp = realloc(projectileManager->projectiles, new_cap * sizeof(Projectile));
        if (temp == NULL) {
            fprintf(stderr, "Chyba: Nepodarilo se realokovat pole pro projektil !\n");
            return;
        }

        projectileManager->projectiles = temp;
        projectileManager->capacity = new_cap;
    }

    Projectile* projectile = &projectileManager->projectiles[projectileManager->size];
    projectile->position = pos;
    projectile->speed = speed;
    projectile->angle = angle;
    projectile->damage = damage;
    projectile->active = true;
    projectile->velocity.x = cosf(angle) * speed;
    projectile->velocity.y = sinf(angle) * speed;
    projectile->radius = 6;
    projectile->instigator = instigator;

    projectileManager->size++;
    
    printf("SPAWN [%zu]: pos=(%.1f, %.1f) vel=(%.1f, %.1f) angle=%.2f\n",
       projectileManager->size, pos.x, pos.y,
       projectile->velocity.x, projectile->velocity.y, angle);
}

void bullet_render(const ProjectileManager *projectileManager, SDL_Renderer* renderer) {
   
    int width = 6;
    int height = 6;

    for (size_t i = 0; i < projectileManager->size; i++) {
        Projectile* projectile = &projectileManager->projectiles[i];
        if (!projectile->active) {
            continue;
        }

        if (projectile->instigator == INSTIGATOR_ENEMY) {
            SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);    
        } else  {
            SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255);
        }

        SDL_Rect rect = {
            (int)(projectile->position.x - width / 2.0f),
            (int)(projectile->position.y - height / 2.0f),
            width, 
            height
    };
        SDL_RenderFillRect(renderer, &rect);
    }
}

void bullet_update(ProjectileManager *projectileManager, float deltaTime, int screen_w, int screen_h) {
    for (size_t i = 0; i < projectileManager->size;) {
        Projectile* projectile = &projectileManager->projectiles[i];

        if (!projectile->active) {
            projectileManager->projectiles[i] = projectileManager->projectiles[projectileManager->size - 1];
            projectileManager->size--;
            continue;
        }

        projectile->position.x += projectile->velocity.x * deltaTime;
        projectile->position.y += projectile->velocity.y * deltaTime;

        if (projectile->position.x < 0 || projectile->position.x > screen_w ||
                projectile->position.y < 0 || projectile->position.y > screen_h) {
                
            projectileManager->projectiles[i] = projectileManager->projectiles[projectileManager->size - 1];
            projectileManager->size--;

            continue;
        }
        i++;
    }
}

void bullet_free(ProjectileManager *projectileManager) {
    free(projectileManager->projectiles);
}
