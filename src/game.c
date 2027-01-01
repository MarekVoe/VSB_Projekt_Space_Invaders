#include "game.h"
#include "SDL_events.h"
#include "SDL_keycode.h"
#include "audio.h"
#include "terry_davis.h"
#include "ui.h"
#include "upgrade.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_mixer.h>

bool sdl_init(Game* game) {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
        fprintf(stderr, "SDL nelze inicializovat! SDL_Error: %s\n", SDL_GetError());
        return false;
    }

    game->window = SDL_CreateWindow(
        "Space Invaders 2.0",     
        100,
        100,
        SCREEN_W,
        SCREEN_H,
        SDL_WINDOW_SHOWN
    );

    game->renderer = SDL_CreateRenderer(game->window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    
    game->gameState = STATE_MENU;
    game->started = false;
    game->start_timer = 3.0f;
    game->elapsed_time = 0.0f;

    bullet_init(&game->projectileManager, 32);
    enemy_init(&game->enemyManager, game->renderer, 32);
    audio_init(&game->audioManager);
    audio_load(&game->audioManager);
    ui_init(game->renderer);
    upgrade_init(&game->upgradeManager, game->renderer);
    terry_init(&game->terry, game->renderer, SCREEN_W);

    if (game->renderer == NULL) {
        SDL_DestroyWindow(game->window);
        fprintf(stderr, "SDL_CreateRenderer Error: %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    if (game->window == NULL) {
        fprintf(stderr, "SDL_CreateWindow Error: %s", SDL_GetError());
        return false;
    }

    SDL_SetWindowPosition(game->window, SDL_WINDOWPOS_CENTERED_DISPLAY(0),
                      SDL_WINDOWPOS_CENTERED_DISPLAY(0));
    return true;
}

void loop(Game* game) {
    player_init(&game->player, game->renderer,  375.0f, 500.0f);
    Uint64 last = SDL_GetPerformanceCounter();

    while(game->running) {
        Uint64 now = SDL_GetPerformanceCounter();
        double deltaTime = (double)((now - last) / (double) SDL_GetPerformanceFrequency());
        last = now;


        while(SDL_PollEvent(&game->event)) {
            if (game->event.type == SDL_QUIT) {
                game->running = false;
            }

            if (game->event.type == SDL_KEYDOWN && game->event.key.keysym.sym == SDLK_ESCAPE) {
                if (game->gameState == STATE_GAME) {
                    game->gameState = STATE_PAUSE;
    } else if (game->gameState == STATE_PAUSE) {
                    game->gameState = STATE_GAME;
                }
            }
            
            // ---- EVENT SWITCH ----
            switch(game->gameState) {
                case STATE_MENU:
                    if (game->event.type == SDL_KEYDOWN && (game->event.key.keysym.sym == SDLK_RETURN || game->event.key.keysym.sym == SDLK_SPACE)) {
                        game->gameState = STATE_GAME;
                    }
                break;

                case STATE_GAME:
                    player_handle_event(&game->player, &game->event, &game->projectileManager, &game->audioManager);
                break;
                
                case STATE_PAUSE:
                // pause_handle_event(game, &game->event);
                break;
                case STATE_GAME_OVER:
                    if (game->event.type == SDL_KEYDOWN && game->event.key.keysym.sym == SDLK_r) {
                        game_reset(game);
                    } else if (game->event.type == SDL_KEYDOWN && game->event.key.keysym.sym == SDLK_ESCAPE) {
                        game->gameState = STATE_MENU;
                    }
                break;
                case STATE_UPGRADE:
                    if (game->event.type == SDL_MOUSEBUTTONDOWN && game->event.button.button == SDL_BUTTON_LEFT) {
                        int upgrade_id = game->upgradeManager.hovered_card;
                        if (upgrade_id >= 0 && upgrade_id < 3) {
                            Upgrade* chosen = &game->upgradeManager.offered[upgrade_id];
                            upgrade_apply(chosen, &game->player);
                            if (chosen->type == UPGRADE_THIRD_TEMPLE) {
                                trigger_third_temple(&game->terry, &game->audioManager);
                            }
                            game->upgradeManager.hovered_card = -1;
                            game->gameState = STATE_GAME;
                        }
                    }
                break;
            }
        }
        #if DEBUG == 1
        fprintf(stdout, "FPS: %.2f\n", 1 / deltaTime);
        #endif

        // ---- UPDATE SWITCH ----
        switch(game->gameState) {
            case STATE_MENU:
                ui_update_main_menu(deltaTime);
                break;    

            case STATE_GAME:
                player_update(&game->player, deltaTime);
                bullet_update(&game->projectileManager, deltaTime, SCREEN_W, SCREEN_H); 
                terry_update(&game->terry, deltaTime, game->enemyManager.enemies, (int) game->enemyManager.size, SCREEN_W);

                if (game->player.health <= 0) {
                    game->player.health = 0;
                    game->gameState = STATE_GAME_OVER;
                }

                if (!game->started) {
                    game->start_timer -= deltaTime;
                    if (game->start_timer <= 0.0f) {
                        game->start_timer = 0.0f;
                        game->started = true; 
                    }
                } else {
                    enemy_update(&game->enemyManager, &game->projectileManager, game->player.position, deltaTime);
                    if (upgrade_update(&game->upgradeManager, &game->player, deltaTime, SCREEN_W, SCREEN_H)) {
                        game->gameState = STATE_UPGRADE;
                    }
                    game->player.score += collision_update(&game->audioManager, &game->projectileManager, &game->enemyManager, &game->player);
                    game->elapsed_time += (float)deltaTime;
                }
                break;
            case STATE_PAUSE:
                //pause_menu_update();
            break;

            case STATE_GAME_OVER:

            break;

            case STATE_UPGRADE:
                // HODINU A PUL JSEM RESIL PROC TO NEFUNGUJE, JENOM ABYCH ZJISTIL, ZE TO MAM VE SPATNYM CASE.... 
                ui_update_upgrade_cards(&game->upgradeManager, deltaTime);
            break;
        }
        

        // ---- RENDER SWITCH ----
        SDL_SetRenderDrawColor(game->renderer, 0, 0, 0, 255);
        SDL_RenderClear(game->renderer);
        
        switch(game->gameState) {
            case STATE_MENU:
                ui_render_main_menu(game->renderer, deltaTime);
            break;    

            case STATE_GAME:
                player_render(&game->player, game->renderer);
                bullet_render(&game->projectileManager, game->renderer);
                enemy_render(&game->enemyManager, game->renderer);
                ui_render(game->renderer, game->player.score, game->player.health, game->player.max_health, game->elapsed_time);
                upgrade_render_pickup(&game->upgradeManager, game->renderer);
                terry_render(&game->terry, game->renderer, SCREEN_W, SCREEN_H);
            break;

            case STATE_GAME_OVER:
                ui_render_game_over(game->renderer, game->player.score, game->elapsed_time, deltaTime);
            break;
            case STATE_PAUSE:
                // pause_menu_render();
            break;

            case STATE_UPGRADE:
            enemy_render(&game->enemyManager, game->renderer);
            bullet_render(&game->projectileManager, game->renderer);
            player_render(&game->player, game->renderer);
            ui_render_upgrade_cards(&game->upgradeManager, game->renderer, SCREEN_W, SCREEN_H);
            break;
    }
        SDL_RenderPresent(game->renderer);
    }
    player_destroy(&game->player);
    bullet_free(&game->projectileManager);
    enemy_free(&game->enemyManager);
    terry_free(&game->terry);
    ui_free();

    SDL_DestroyRenderer(game->renderer);
    SDL_DestroyWindow(game->window);
    Mix_CloseAudio();
    SDL_Quit();
}

void game_reset(Game* game) {
    game->player.max_health = 3;
    game->player.health = game->player.max_health;
    game->player.score = 0;
    game->player.position.x = SCREEN_W / 2.0f - game->player.size.x * 0.5f;
    game->player.position.y = SCREEN_H / 2.0f - game->player.size.y * 0.5f;

    game->enemyManager.size = 0;
    game->enemyManager.spawn_timer = 0.0f;

    game->projectileManager.size = 0;
    game->elapsed_time = 0.0f;
    game->start_timer = 3.0f;
    game->started = false;
    game->gameState = STATE_GAME;

    game->upgradeManager.pickup_active = false;
    game->upgradeManager.spawn_timer = 0.0f;
    game->upgradeManager.hovered_card = -1;

    game->player.has_compiler_shield = false;
    game->player.shield_angle = 0.0f;

    for (size_t i = 0; i < 3; i++) {
        game->upgradeManager.card_scales[i] = 1.0f;
    }
}
