#include "../include/ui.h"
#include "SDL_pixels.h"
#include "SDL_render.h"
#include <SDL2/SDL_ttf.h>
#include <wchar.h>

static TTF_Font* global_font = NULL;

static void render_text(SDL_Renderer* renderer, const char* text, int x, int y, SDL_Color color) {
    if (global_font == NULL) return;
    if (text == NULL) return;

    SDL_Surface* surface = TTF_RenderText_Blended(global_font, text, color);
    if (surface == NULL) {
        fprintf(stderr, "TTF_RenderText_Blended error: %s\n", TTF_GetError());
        return;
    }

    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    if (texture == NULL) {
        SDL_FreeSurface(surface);
        return;
    }

    SDL_Rect dest = {x,y, surface->w, surface->h};
    SDL_FreeSurface(surface);

    SDL_RenderCopy(renderer, texture, NULL, &dest);
    SDL_DestroyTexture(texture);
}

void ui_init(SDL_Renderer *renderer) {
    if (TTF_Init() == -1) {
        fprintf(stderr, "TTF_Init error: %s\n", TTF_GetError());
        return;
    }
    global_font = TTF_OpenFont("assets/fonts/font.ttf", 12);
    if (global_font == NULL) {
        fprintf(stderr, "TTF_OpenFont error: %s\n", TTF_GetError());
        return;
    }
}

void ui_free() {
    if (global_font != NULL) {
        TTF_CloseFont(global_font);
        global_font = NULL;
    }
    TTF_Quit();
}


void ui_render(SDL_Renderer *renderer, int score, int health, int max_health, float elapsedTime) {
    if (global_font == NULL) return;

    SDL_Color whiteColor = {255, 255, 255, 255};
    char buffer[64];

    snprintf(buffer, sizeof(buffer), "Score: %d", score);
    render_text(renderer, buffer, 20, 16, whiteColor);
    
    snprintf(buffer, sizeof(buffer), "Health: %d/%d", health, max_health);
    render_text(renderer, buffer, 446, 16, whiteColor);

    int total_seconds = (int) elapsedTime;
    int minutes = total_seconds / 60;
    int seconds = total_seconds % 60;
    snprintf(buffer, sizeof(buffer), "Time elapsed: %02d:%02d", minutes, seconds);
    render_text(renderer, buffer, 892, 16, whiteColor);
}
