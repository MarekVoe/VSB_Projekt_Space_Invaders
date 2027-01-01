#ifndef UI_HEADER_H
#define UI_HEADER_H

#include <stdbool.h>
#include <SDL2/SDL_render.h>

#include "upgrade.h"

void ui_init(SDL_Renderer* renderer);
void ui_render(SDL_Renderer* renderer, int score, int health, int max_health, float elapsedTime);
void ui_render_game_over(SDL_Renderer* renderer, int score, float elapsedTime, float deltaTime);
void ui_render_main_menu(SDL_Renderer* renderer, float deltaTime);
void ui_render_upgrade_cards(UpgradeManager *upgradeManager, SDL_Renderer *renderer, int screen_w, int screen_h);
void ui_update_upgrade_cards(UpgradeManager* upgradeManager, float deltaTime);
void ui_update_main_menu(float deltaTime);
void ui_free();

extern float background_timer;
extern SDL_Texture* bg_layer_one;
extern SDL_Texture* bg_layer_two;
extern SDL_Texture* bg_layer_three;
extern int background_w;
extern int background_h;

#endif
