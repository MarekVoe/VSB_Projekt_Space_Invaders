#include "../include/ui.h"
#include <SDL2/SDL_ttf.h>

static TTF_Font* global_font = NULL;

void ui_init(SDL_Renderer *renderer) {
    if (TTF_Init() == -1) {
        fprintf(stderr, "TTF_Init error: %s\n", TTF_GetError());
        return;
    }
    global_font = TTF_OpenFont("assets/fonts/font.ttf", 24);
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

}
