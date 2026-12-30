#include "ui.h"
#include <SDL_pixels.h>
#include <SDL_render.h>
#include <SDL_ttf.h>
#include <stdbool.h>
#include <stdio.h>

static TTF_Font* global_font = NULL;
static TTF_Font* title_font  = NULL;

static void render_text(SDL_Renderer* renderer, TTF_Font* font, const char* text, int x, int y, SDL_Color color, bool centered) {
    if (font == NULL || text == NULL) return;

    SDL_Surface* surface = TTF_RenderText_Blended(font, text, color);
    if (surface == NULL) {
        fprintf(stderr, "TTF_RenderText_Blended error: %s\n", TTF_GetError());
        return;
    }

    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    if (texture == NULL) {
        SDL_FreeSurface(surface);
        return;
    }

    int draw_x = centered ? x - surface->w / 2 : x;
    int draw_y = centered ? y - surface->h / 2 : y;
    SDL_Rect dest = {draw_x, draw_y, surface->w, surface->h};
    SDL_FreeSurface(surface);

    SDL_RenderCopy(renderer, texture, NULL, &dest);
    SDL_DestroyTexture(texture);
}

void ui_init(SDL_Renderer *renderer) {
    (void)renderer;
    if (TTF_Init() == -1) {
        fprintf(stderr, "TTF_Init error: %s\n", TTF_GetError());
        return;
    }

    global_font = TTF_OpenFont("assets/fonts/font.ttf", 12);
    title_font  = TTF_OpenFont("assets/fonts/font.ttf", 48);

    if (global_font == NULL || title_font == NULL) {
        fprintf(stderr, "TTF_OpenFont error: %s\n", TTF_GetError());
        return;
    }
}

void ui_free() {
    if (global_font != NULL) {
        TTF_CloseFont(global_font);
        global_font = NULL;
    }
    if (title_font != NULL) {
        TTF_CloseFont(title_font);
        title_font = NULL;
    }
    TTF_Quit();
}

void ui_render(SDL_Renderer *renderer, int score, int health, int max_health, float elapsedTime) {
    if (global_font == NULL) return;

    SDL_Color whiteColor = {255, 255, 255, 255};
    char buffer[64];

    snprintf(buffer, sizeof(buffer), "Score: %d", score);
    render_text(renderer, global_font, buffer, 20, 16, whiteColor, false);

    snprintf(buffer, sizeof(buffer), "Health: %d/%d", health, max_health);
    render_text(renderer, global_font, buffer, 446, 16, whiteColor, false);

    int total_seconds = (int)elapsedTime;
    int minutes = total_seconds / 60;
    int seconds = total_seconds % 60;
    snprintf(buffer, sizeof(buffer), "Time elapsed: %02d:%02d", minutes, seconds);
    render_text(renderer, global_font, buffer, 892, 16, whiteColor, false);
}

void ui_render_game_over(SDL_Renderer *renderer, int score, float elapsedTime, float deltaTime) {
    (void)deltaTime;
    if (global_font == NULL || title_font == NULL) return;

    SDL_Color redColor   = {255, 0, 0, 255};
    SDL_Color whiteColor = {255, 255, 255, 255};
    char buffer[64];

    render_text(renderer, title_font, "GAME OVER !", 1280 / 2, 280, redColor, true);

    snprintf(buffer, sizeof(buffer), "Score: %d", score);
    render_text(renderer, global_font, buffer, 1280 / 2, 360, whiteColor, true);

    int minutes = (int)elapsedTime / 60;
    int seconds = (int)elapsedTime % 60;
    snprintf(buffer, sizeof(buffer), "Time survived: %02d:%02d", minutes, seconds);
    render_text(renderer, global_font, buffer, 1280 / 2, 390, whiteColor, true);

    render_text(renderer, global_font, "Press R to Restart", 1280 / 2, 430, whiteColor, true);
}
