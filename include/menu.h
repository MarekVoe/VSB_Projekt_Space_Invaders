#ifndef MENU_HEADER_H
#define MENU_HEADER_H
#include <SDL2/SDL.h>
#include <SDL2/SDL_render.h>
#include <stdbool.h>
#include <SDL2/SDL_ttf.h>

typedef struct {
    SDL_Rect buttonRect;
    SDL_Rect buttonText;
    SDL_Texture* textTexture;
    bool hovered;
} MenuButton;

typedef struct {
    TTF_Font* font;
    MenuButton buttons[2];

    SDL_Texture* titleTexture;
    SDL_Rect titleRect;

    int selectedIndex;
} Menu;

bool menu_init(Menu* menu, SDL_Renderer* renderer, const char* fontPath, int screen_w, int screen_h);
void menu_handle_event(Menu* menu, SDL_Event* event);
void menu_render(const Menu* menu, SDL_Renderer* renderer);
void menu_destroy(Menu* menu);

#endif
