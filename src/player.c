#include "../include/player.h"
#include "../include/bullet.h"
#include <SDL2/SDL_mixer.h>
#include <math.h>

void player_init(Player* player, SDL_Renderer* renderer, const float start_x, const float start_y) {
    player->position.x = start_x;
    player->position.y = start_y;
    player->size.x = 64;
    player->size.y = 64;
    player->speed = 300.0f;
    player->texture = NULL;
    player->shoot_sound = Mix_LoadWAV("assets/sounds/player_shoot.ogg");
    player->score = 0;

    if (player->shoot_sound == NULL) {
        fprintf(stderr, "Error pri nacitani zvuku: %s\n", Mix_GetError());
    }

    SDL_Surface* surface = IMG_Load("assets/images/T_PlayerShip.png");
    if (surface == NULL) {
        fprintf(stderr, "Nepodarilo se nacist texturu lodi, IMG_Error: %s", IMG_GetError());
    } else {
        player->texture = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }
}

void player_handle_event(Player* player, SDL_Event* event, ProjectileManager* projectileManager) {
    if (event->type == SDL_MOUSEBUTTONDOWN) {
        if (event->button.button == SDL_BUTTON_LEFT) {
            float offset = player->size.y / 2.0f;
            float center_x = player->position.x + (player->size.x / 2.0f);
            float center_y = player->position.y + (player->size.y / 2.0f);

            float angle_rad = (player->angle - 90.0f) * (M_PI / 180.0f);

            Vector2D spawn_pos = { 
                center_x + cosf(angle_rad) * offset,
                center_y + sinf(angle_rad) * offset
            };
 
            bullet_spawn(projectileManager, spawn_pos, 500.0f, angle_rad, 100);
            
            Mix_PlayChannel(-1, player->shoot_sound, 0);
        }
    }
}

void player_update(Player* player, float deltaTime) {
    const Uint8* keyState = SDL_GetKeyboardState(NULL);

    // SDL_GetMouseState v SDL2 bere pouze int, asi ?
    int mouseX = 0;
    int mouseY = 0;

    // Get pozice kurzoru, pro rotaci hrace
    SDL_GetMouseState(&mouseX, &mouseY);
    player->cursor.x = (float) mouseX;
    player->cursor.y = (float) mouseY;

    // Vypocet stredu textury hrace
    Vector2D centerPos = {
        player->position.x + (player->size.x / 2.0f),
        player->position.y + (player->size.y / 2.0f)
    };

    Vector2D mousePos = { player->cursor.x, player->cursor.y };
    Vector2D direction = diff_vector(&centerPos, &mousePos);
    player->angle = calculate_angle(&direction) + 90.0f;

    if (keyState[SDL_SCANCODE_LEFT] || keyState[SDL_SCANCODE_A]) {
        player->position.x -= player->speed * deltaTime;
    }
    if (keyState[SDL_SCANCODE_RIGHT] || keyState[SDL_SCANCODE_D]) {
        player->position.x += (player->speed) * deltaTime;
    }

    if (keyState[SDL_SCANCODE_UP] || keyState[SDL_SCANCODE_W]) {
        player->position.y -= player->speed * deltaTime;
    }

    if (keyState[SDL_SCANCODE_DOWN] || keyState[SDL_SCANCODE_S]) {
        player->position.y += player->speed * deltaTime;
    }
}

void player_render(Player* player, SDL_Renderer* renderer) {
    SDL_Rect dest = {
        (int)player->position.x,
        (int)player->position.y,
        player->size.x,
        player->size.y
    };

    if (player->texture != NULL) {
        // Musel jsem otocit .png texturu o 90 stupnu doprava
        SDL_RenderCopyEx(renderer, player->texture, NULL, &dest, player->angle, NULL, SDL_FLIP_NONE);
    } else {
       SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
       SDL_RenderFillRect(renderer, &dest);
    }
}

void player_destroy(Player* player) {
    if (player->texture != NULL) {
        SDL_DestroyTexture(player->texture);
        player->texture = NULL;
    }

    if (player->shoot_sound != NULL) {
        Mix_FreeChunk(player->shoot_sound);
        player->shoot_sound = NULL;
    }
}
