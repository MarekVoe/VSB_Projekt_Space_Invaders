#ifndef PLAYER_HEADER_H
#define PLAYER_HEADER_H
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include "../include/utils.h"
#include "../include/vector2d.h"
#include "../include/bullet.h"
#include <SDL2/SDL_mixer.h>

typedef struct {
    Vector2D position;
    Vector2D size;
    Vector2D cursor;
    float speed;
    float angle;
    SDL_Texture* texture;
    // TODO: separate audio logic to audio.c and audio.h
    Mix_Chunk *shoot_sound;
    int score;
} Player;


void player_init(Player* player, SDL_Renderer* renderer, const float start_x, const float start_y);
void player_handle_event(Player* player, SDL_Event* event, ProjectileManager* projectileManager);
void player_update(Player* player, float deltaTime);
void player_render(Player* player, SDL_Renderer* renderer);
void player_destroy(Player* player);
void shoot_bullet(Player* player);

#endif
