#include "../include/menu.h"
#include <SDL2/SDL_error.h>
#include <SDL2/SDL_rect.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include <wchar.h>

static SDL_Texture* createTextureFromText(SDL_Renderer* renderer, TTF_Font* font, const char* text, 
        SDL_Color color, int* outW, int* outH) {
    SDL_Surface* surface = TTF_RenderText_Blended(font, text, color);
    if (surface == NULL) {
        fprintf(stderr, "TTF_RenderText_Blended error: %s \n", TTF_GetError());
        return NULL;
    }

    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    if (texture == NULL) {
        fprintf(stderr, "SDL_CreateTextureFromSurface error: %s\n", SDL_GetError());
    } else {
        if (outW) *outW = surface->w;
        if (outH) *outH = surface->h;
    }

    SDL_FreeSurface(surface);
    return texture;
}

bool menu_init(Menu *menu, SDL_Renderer *renderer, const char *fontPath, int screen_w, int screen_h) {
    menu->font = TTF_OpenFont(fontPath, 36);
    if (menu->font == NULL) {
        fprintf(stderr, "Nepodarilo se nacist font '%s': %s\n", fontPath, TTF_GetError());
        return false;
    }

    SDL_Color whiteColor = {255, 255, 255, 255};

    int tw = 0, th = 0;
    menu->titleTexture = createTextureFromText(renderer, menu->font, "Space Invaders 2.0", whiteColor, &tw, &th);
    menu->titleRect = (SDL_Rect) {
        .x = (screen_h - tw) / 2,
        .y = screen_w / 4 - th / 2,
        .w = tw,
        .h = th
    };
    
    const char* labels[2] = {"PLAY", "QUIT"};
    int buttonW = 240;
    int buttonH = 60;
    int startY = screen_h / 2;
    int gap = 25;

    menu->selectedIndex = 0;

    for (int i = 0; i < 2; i++) {
        MenuButton* button = &menu->buttons[i];

        button->buttonRect = (SDL_Rect) {
            .x = (screen_w - buttonW) / 2,
            .y = startY + i * (buttonH + gap),
            .w = buttonW, 
            .h = buttonH
        };

        button->hovered = (i == 0);

        int bw = 0, bh = 0;
        button->textTexture = createTextureFromText(renderer, menu->font, labels[i], whiteColor, &bw, &bh);
        button->buttonText = (SDL_Rect) {
            .x = button->buttonRect.x + (buttonW - bw) / 2,
            .y = button->buttonRect.y + (buttonH - bh) / 2,
            .w = bw,
            .h = bh    
        };
    }
    return true;
}

void menu_render(const Menu *menu, SDL_Renderer* renderer) {
    if (menu->titleTexture) {
        SDL_RenderCopy(renderer, menu->titleTexture, NULL, &menu->titleRect);
    }

    for (int i = 0; i < 2; i++) {
        const MenuButton* button = &menu->buttons[i];

        if (button->hovered) {
            SDL_SetRenderDrawColor(renderer, 60, 120, 200, 255);
        } else {
            SDL_SetRenderDrawColor(renderer, 35, 35, 45, 255);
        }
        SDL_RenderFillRect(renderer, &button->buttonRect);
    }
}

