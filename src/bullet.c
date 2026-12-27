#include "../include/bullet.h"
#include <stdlib.h>
#include <stdio.h>


void bullet_init(ProjectileManager* projectileManager, size_t capacity) {
    projectileManager->projectiles = (Projectile*) malloc(sizeof(Projectile) * capacity);
    projectileManager->size = 0;
    projectileManager->capacity = capacity;
}

void bullet_spawn(ProjectileManager *projectileManager, Vector2D pos, float speed, float angle, int damage) {
    // HODINU JSEM NAD TIMHLE SEDEL, PROTOZE MI TO EXTREMNE LAGOVALO PO CHVILCE STRILENI. JENOM ABYCH ZJISTIL, ZE TO POROVNAVANI MAM OTOCENY...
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

    Projectile *projectile = &projectileManager->projectiles[projectileManager->size];
    projectile->position = pos;
    projectile->speed = speed;
    projectile->angle = angle;
    projectile->damage = damage;
    projectile->active = true;

    projectileManager->size++;
}

void bullet_render(const ProjectileManager *projectileManager, SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255);
    
    int width = 6;
    int height = 12;

    for (size_t i = 0; i < projectileManager->size; i++) {
        Projectile* projectile = &projectileManager->projectiles[i];
        if (!projectile->active) {
            continue;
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
