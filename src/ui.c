#include "ui.h"
#include "SDL_image.h"
#include "SDL_rect.h"
#include <SDL_pixels.h>
#include <SDL_render.h>
#include <SDL_ttf.h>
#include <stdbool.h>
#include <stdio.h>

static TTF_Font* global_font = NULL;
static TTF_Font* game_over_title_font  = NULL;
static TTF_Font* title_font = NULL;

float background_timer = 0.0f;
SDL_Texture* bg_layer_one = NULL;
SDL_Texture* bg_layer_two = NULL;
SDL_Texture* bg_layer_three = NULL;
int background_w = 0;
int background_h = 0;

static void render_text(SDL_Renderer* renderer, TTF_Font* font, const char* text, int x, int y, SDL_Color color, bool centered, bool wrapped, int wrap_width) {
    if (font == NULL || text == NULL) return;

    SDL_Surface* surface = NULL;
    if (wrapped) {
        surface = TTF_RenderText_Blended_Wrapped(font, text, color, wrap_width);
    } else {
        surface = TTF_RenderText_Blended(font, text, color);

    }

    if (surface == NULL) {
        fprintf(stderr, "TTF_RenderText error: %s\n", TTF_GetError());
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

    TTF_SetFontWrappedAlign(global_font, TTF_WRAPPED_ALIGN_CENTER);

    global_font = TTF_OpenFont("assets/fonts/font.ttf", 12);
    game_over_title_font  = TTF_OpenFont("assets/fonts/font.ttf", 48);
    title_font = TTF_OpenFont("assets/fonts/font.ttf", 50);

    if (global_font == NULL || game_over_title_font == NULL || title_font == NULL) {
        fprintf(stderr, "TTF_OpenFont error: %s\n", TTF_GetError());
        return;
    }

    background_timer = 0.0f;
    bg_layer_one = IMG_LoadTexture(renderer, "assets/images/T_Background_1.png");
    bg_layer_two = IMG_LoadTexture(renderer, "assets/images/T_Background_2.png");
    bg_layer_three = IMG_LoadTexture(renderer, "assets/images/T_Background_3.png");
    background_w = 0;
    background_h = 0;

    if (bg_layer_one != NULL) {
        SDL_QueryTexture(bg_layer_one, NULL, NULL, &background_w, &background_h);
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

    if (title_font != NULL) {
        TTF_CloseFont(title_font);
        title_font = NULL;
    }

    if (bg_layer_one != NULL) {
        SDL_DestroyTexture(bg_layer_one);
        bg_layer_one = NULL;
    }

    if (bg_layer_two != NULL) {
        SDL_DestroyTexture(bg_layer_two);
        bg_layer_two = NULL;
    }

    if (bg_layer_three != NULL) {
        SDL_DestroyTexture(bg_layer_three);
        bg_layer_three = NULL;
    }
    TTF_Quit();
}

void ui_render(SDL_Renderer *renderer, int score, int health, int max_health, float elapsedTime) {
    if (global_font == NULL) return;

    SDL_Color whiteColor = {255, 255, 255, 255};
    char buffer[64];

    snprintf(buffer, sizeof(buffer), "Score: %d", score);
    render_text(renderer, global_font, buffer, 20, 16, whiteColor, false, false, 0);

    snprintf(buffer, sizeof(buffer), "Health: %d/%d", health, max_health);
    render_text(renderer, global_font, buffer, 446, 16, whiteColor, false, false, 0);

    int total_seconds = (int)elapsedTime;
    int minutes = total_seconds / 60;
    int seconds = total_seconds % 60;
    snprintf(buffer, sizeof(buffer), "Time elapsed: %02d:%02d", minutes, seconds);
    render_text(renderer, global_font, buffer, 892, 16, whiteColor, false, false, 0);
}

void ui_render_game_over(SDL_Renderer *renderer, int score, float elapsedTime, float deltaTime) {
    (void)deltaTime;
    if (global_font == NULL || game_over_title_font == NULL) return;

    SDL_Color redColor   = {255, 0, 0, 255};
    SDL_Color whiteColor = {255, 255, 255, 255};
    char buffer[64];

    render_text(renderer, game_over_title_font, "GAME OVER!", 1280 / 2, 280, redColor, true, false, 0);

    snprintf(buffer, sizeof(buffer), "Score: %d", score);
    render_text(renderer, global_font, buffer, 1280 / 2, 360, whiteColor, true, false, 0);

    int minutes = (int)elapsedTime / 60;
    int seconds = (int)elapsedTime % 60;
    snprintf(buffer, sizeof(buffer), "Time survived: %02d:%02d", minutes, seconds);
    render_text(renderer, global_font, buffer, 1280 / 2, 390, whiteColor, true, false, 0);

    render_text(renderer, global_font, "Press R to Restart", 1280 / 2, 430, whiteColor, true, false, 0);
    render_text(renderer, global_font, "Press ESC to return to main menu", 1280 / 2, 630, whiteColor, true, false, 0);
}

void ui_render_upgrade_cards(UpgradeManager *upgradeManager, SDL_Renderer *renderer, int screen_w, int screen_h) {
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 180);
    SDL_Rect overlay = {0, 0, screen_w, screen_h};
    SDL_RenderFillRect(renderer, &overlay);

    SDL_Color whiteColor  = {255, 255, 255, 255};
    SDL_Color shadowColor = {0, 0, 0, 220};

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

        int title_y = 120;
        render_text(renderer, title_font, "Choose upgrade", screen_w / 2, title_y, whiteColor, true, false, 0);

        if (texture != NULL) {
            SDL_RenderCopy(renderer, texture, NULL, &draw_rect);
            int center_x = draw_rect.x + draw_rect.w / 2;

            // TO JE PAIN TO NAPOZICOVAT TAK ABY TO SEDELO PRESNE DO TY KARTY
            int upgrade_name_y_pos = draw_rect.y + draw_rect.h * 0.16f;
            int upgrade_description_y_pos = draw_rect.y + draw_rect.h * 0.78f;

            render_text(renderer, global_font, upgrade->name, center_x + 2, upgrade_name_y_pos + 2, shadowColor, true, false, 0);
            render_text(renderer, global_font, upgrade->name, center_x, upgrade_name_y_pos, whiteColor, true, false, 0);

            render_text(renderer, global_font, upgrade->description, center_x + 2, upgrade_description_y_pos + 2, shadowColor, true, false, 0);
            render_text(renderer, global_font, upgrade->description, center_x, upgrade_description_y_pos, whiteColor, true, false, 0);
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

void ui_update_main_menu(float deltaTime) {
    background_timer += deltaTime;
}

void ui_render_main_menu(SDL_Renderer *renderer, float deltaTime) {
    SDL_Color whiteColor = {255, 255, 255, 255};
    SDL_Color shadowColor = {0, 0, 0, 220};

    if (!bg_layer_one || !bg_layer_two || !bg_layer_three || background_w == 0) return;

    int bg_frames_count = 9;
    int frame_w = background_w / bg_frames_count;
    float bg_speed = 12.0f;
    int current_frame = ((int)(background_timer * bg_speed)) % bg_frames_count;

    SDL_Rect background = { current_frame * frame_w, 0, frame_w, background_h };

    SDL_RenderCopy(renderer, bg_layer_one, &background, NULL);
    SDL_RenderCopy(renderer, bg_layer_two, &background, NULL);
    SDL_RenderCopy(renderer, bg_layer_three, &background, NULL);

    render_text(renderer, title_font, "Space Invaders 2.0", 1280 / 2, 184, shadowColor, true, false, 0);
    render_text(renderer, title_font, "Space Invaders 2.0", 1280 / 2, 180, whiteColor, true, false, 0);

    render_text(renderer, global_font, "Press ENTER or SPACE to start", 1280 / 2, 264, shadowColor, true, false, 0);
    render_text(renderer, global_font, "Press ENTER or SPACE to start", 1280 / 2, 260, whiteColor, true, false, 0); 
}

