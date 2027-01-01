#include "terry_davis.h"
#include "SDL_image.h"
#include "SDL_render.h"
#include "audio.h"

void terry_init(Terry *terry, SDL_Renderer *renderer, int screen_w) {
    terry->state = TERRY_IDLE;
    terry->targetY = 30.0f;
    terry->position.x = (screen_w / 2.0f) - 100.0f;
    terry->position.y = -250.0f;
    terry->timer = 0.0f;
    terry->quoteCount = 0.0f;

    terry->texture = IMG_LoadTexture(renderer, "assets/images/T_TerryDavis.png");
    if (!terry->texture) {
        fprintf(stderr, "Nepodarilo se nacist texturu T_TerryDavis.png: %s\n", IMG_GetError());
    }
}

void trigger_third_temple(Terry* terry, AudioManager* audioManager) {
    if(terry->state == TERRY_IDLE) {
        terry->state = TERRY_DESCENDING;
        terry->timer = 0.0f;

        SoundEffect quote = SOUND_TERRY_QUOTE_ONE + (rand() % 3);
        audio_play_sound(audioManager, quote);    
    }
}

void terry_update(Terry *terry, float deltaTime, Enemy *enemies, int maxEnemies, int screen_w) {
   float move_speed = 250.0f;

   switch(terry->state) {
        case TERRY_IDLE:
            break;

        case TERRY_DESCENDING:
            terry->position.y += move_speed * deltaTime;
            if (terry->position.y >= terry->targetY) {
                terry->position.y = terry->targetY;
                terry->timer = 5.0f;
                terry->state = TERRY_FIRING;
            }
            break;

        case TERRY_FIRING:
                terry->timer -= deltaTime;
                for (size_t i = 0; i < maxEnemies; i++) {
                    if (enemies[i].active) {
                        enemies[i].active = false;
                        // TODO: Add score
                    }
                }

                if (terry->timer <= 0.0f) {
                    terry->state = TERRY_ASCENDING;
                }
            break;

        case TERRY_ASCENDING:
                terry->position.y -= move_speed * deltaTime;
                if (terry->position.y <= -250.0f) {
                    terry->position.y = -250.0f;
                    terry->state = TERRY_IDLE;
                }
            break;
   }
}

void terry_render(Terry *terry, SDL_Renderer *renderer, int screen_w, int screen_h) {
    if (terry->state == TERRY_IDLE) return;

    if (terry->state == TERRY_FIRING) {
        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(renderer, 255, 255, 100, 100);
        SDL_Rect laser = {
            (int)terry->position.x + 20,
            (int)terry->position.y + 150,
            160,
            screen_h
    };
        SDL_RenderFillRect(renderer, &laser);
    }

    SDL_Rect dest = {
        (int)terry->position.x,
        (int)terry->position.y,
        200, 
        200
    };
    if (terry->texture) {
        SDL_RenderCopy(renderer, terry->texture, NULL, &dest);
    } else {
        SDL_SetRenderDrawColor(renderer, 255, 200,  0, 255);
        SDL_RenderFillRect(renderer, &dest);
    }
}

void terry_free(Terry* terry) {
    if (terry->texture) {
        SDL_DestroyTexture(terry->texture);
        terry->texture = NULL;
    }

    for (size_t i = 0; i < 3; i++) {
        if (terry->quotes[i]) {
            terry->quotes[i] = NULL;
        }
    }
}
