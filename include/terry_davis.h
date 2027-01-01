#ifndef TERRY_HEADER_H
#define TERRY_HEADER_H
#include "SDL_mixer.h"
#include "enemy.h"
#include "vector2d.h"
#include "audio.h"

typedef enum {
    TERRY_IDLE,
    TERRY_DESCENDING,
    TERRY_FIRING,
    TERRY_ASCENDING
} TerryState;

typedef struct {
    TerryState state;
    Vector2D position;
    float targetY;
    float timer;
    SDL_Texture* texture;
    Mix_Chunk* quotes[3];
    int quoteCount;
} Terry;

void terry_init(Terry* terry, SDL_Renderer* renderer, int screen_w);
void trigger_third_temple(Terry* terry, AudioManager* audioManager);
void terry_update(Terry* terry, float deltaTime, Enemy* enemies, int maxEnemies, int screen_w);
void terry_render(Terry* terry, SDL_Renderer* renderer, int screen_w, int screen_h);
void terry_free(Terry* terry);

#endif
