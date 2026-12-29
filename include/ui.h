#ifndef UI_HEADER_H
#define UI_HEADER_H

#include <SDL2/SDL_render.h>
void ui_init(SDL_Renderer* renderer);
void ui_render(SDL_Renderer* renderer, int score, int health, int max_health, float elapsedTime);
void ui_free();

#endif
