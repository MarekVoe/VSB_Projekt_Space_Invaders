#ifndef PLAYER_HEADER_H
#define PLAYER_HEADER_H
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>
#include "audio.h"
#include "vector2d.h"
#include "bullet.h"

typedef struct {
    Vector2D position;
    Vector2D size;
    Vector2D cursor;
    float speed;
    float angle;
    SDL_Texture* texture;
    float health;
    int max_health;
    int score;
    float damage;
    float shield_angle;
    bool has_compiler_shield;
    SDL_Texture* shieldTexture;
} Player;

void player_init(Player* player, SDL_Renderer* renderer, const float start_x, const float start_y);
void player_handle_event(Player* player, SDL_Event* event, ProjectileManager* projectileManager, AudioManager* audioManager);
void player_update(Player* player, float deltaTime);
void player_render(Player* player, SDL_Renderer* renderer);
void player_destroy(Player* player);
void shoot_bullet(Player* player);

#endif
