#include "ui.h"
#include "SDL_rect.h"
#include <SDL_pixels.h>
#include <SDL_render.h>
#include <SDL_ttf.h>
#include <stdbool.h>
#include <stdio.h>

static TTF_Font* global_font = NULL;
static TTF_Font* game_over_title_font  = NULL;
static TTF_Font* title_font = NULL;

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
    game_over_title_font  = TTF_OpenFont("assets/fonts/font.ttf", 48);
    title_font = TTF_OpenFont("assets/fonts/font.ttf", 50);

    if (global_font == NULL || game_over_title_font == NULL || title_font == NULL) {
        fprintf(stderr, "TTF_OpenFont error: %s\n", TTF_GetError());
        return;
    }
}

void ui_free() {
    if (global_font != NULL) {
        TTF_CloseFont(global_font);
        global_font = NULL;
    }
    if (game_over_title_font != NULL) {
        TTF_CloseFont(game_over_title_font);
        game_over_title_font = NULL;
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
    if (global_font == NULL || game_over_title_font == NULL) return;

    SDL_Color redColor   = {255, 0, 0, 255};
    SDL_Color whiteColor = {255, 255, 255, 255};
    char buffer[64];

    render_text(renderer, game_over_title_font, "GAME OVER !", 1280 / 2, 280, redColor, true);

    snprintf(buffer, sizeof(buffer), "Score: %d", score);
    render_text(renderer, global_font, buffer, 1280 / 2, 360, whiteColor, true);

    int minutes = (int)elapsedTime / 60;
    int seconds = (int)elapsedTime % 60;
    snprintf(buffer, sizeof(buffer), "Time survived: %02d:%02d", minutes, seconds);
    render_text(renderer, global_font, buffer, 1280 / 2, 390, whiteColor, true);

    render_text(renderer, global_font, "Press R to Restart", 1280 / 2, 430, whiteColor, true);
}

void ui_render_upgrade_cards(UpgradeManager *upgradeManager, SDL_Renderer *renderer, int screen_w, int screen_h) {
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 180);
    SDL_Rect overlay = {0, 0, screen_w, screen_h};
    SDL_RenderFillRect(renderer, &overlay);

    for (size_t i = 0; i < 3; i++) {
        Upgrade* upgrade = &upgradeManager->offered[i];
        SDL_Rect* rect = &upgradeManager->card_rects[i];
        float scale = upgradeManager->card_scales[i];

        int draw_w = (int)(rect->w * scale);
        int draw_h = (int)(rect->h * scale);
        SDL_Rect draw_rect = {
            rect->x - (draw_w - rect->w) / 2,
            rect->y - (draw_h - rect->h) / 2,
            draw_w,
            draw_h
        };

        SDL_Texture* texture = upgradeManager->card_textures[upgrade->rarity];

        if (texture != NULL) {
            SDL_RenderCopy(renderer, texture, NULL, &draw_rect);
            int center_x = draw_rect.x + draw_rect.w / 2;
            SDL_Color whiteColor = {255,255,255,255};
            render_text(renderer, global_font, upgrade->name, center_x, draw_rect.y + 45, whiteColor, true);
            render_text(renderer, global_font, upgrade->description, center_x, draw_rect.y + 180, whiteColor, true);
        } else {
            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
            SDL_RenderFillRect(renderer, &draw_rect);
        }
    }
}

void ui_update_upgrade_cards(UpgradeManager *upgradeManager, float deltaTime) {
    int mouse_x, mouse_y = 0;
    SDL_GetMouseState(&mouse_x, &mouse_y);
    SDL_Point mouse_point = {mouse_x, mouse_y};

    upgradeManager->hovered_card = -1;
    float transition_speed = 12.0f;
    
    for (size_t i = 0; i < 3; i++) {
        float target_scale = 1.0f;

        if (SDL_PointInRect(&mouse_point, &upgradeManager->card_rects[i])) {
            target_scale = 1.1f;
            upgradeManager->hovered_card = i;
        }

        float transition = transition_speed * deltaTime;
        if (transition > 1.0f) transition = 1.0f;
        upgradeManager->card_scales[i] += (target_scale - upgradeManager->card_scales[i]) * transition;
    }
}

void ui_render_main_menu(SDL_Renderer *renderer, float deltaTime) {
    SDL_Color whiteColor = {255, 255, 255, 255};

    render_text(renderer, title_font, "Space Invaders 2.0", 1280 / 2, 180, whiteColor, true);
}

