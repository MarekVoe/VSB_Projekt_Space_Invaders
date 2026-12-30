#include "upgrade.h"
#include "SDL_blendmode.h"
#include "SDL_render.h"
#include <wchar.h>

static const Upgrade ALL_UPGRADES[UPGRADE_COUNT] = {
    { "Damage +", "+20% Damage", RARITY_COMMON, NULL, UPGRADE_DAMAGE },
    { "+ 1 HP", "+ 1 Max HP & heal", RARITY_UNCOMMON, NULL, UPGRADE_HEALTH },
    { "Thrusters +", "+ 50 rychlost lodi", RARITY_UNCOMMON, NULL, UPGRADE_SPEED },
    { "Third holy temple", "Laser vymaze veskere nepratele na obrazovce", RARITY_HOLY_C, NULL, UPGRADE_THIRD_TEMPLE }, 
    { "Compiler of heaven", "Holy C stit odrazejici strely nepratel", RARITY_HOLY_C, NULL, UPGRADE_COMPILER_OF_HEAVEN }
};


void upgrade_init(UpgradeManager *upgradeManager, SDL_Renderer* renderer) {
    upgradeManager->pickup_active = false;
    upgradeManager->pickup_radius = 20.0f;
    upgradeManager->spawn_timer = 0.0f;
    upgradeManager->spawn_interval = 10.0f;

    upgradeManager->pickup_texture = IMG_LoadTexture(renderer, "assets/images/T_UpgradePickup.png");
    upgradeManager->card_textures[RARITY_COMMON]   = IMG_LoadTexture(renderer, "assets/images/T_Common_UpgradeCard.png");
    upgradeManager->card_textures[RARITY_UNCOMMON] = IMG_LoadTexture(renderer, "assets/images/T_Uncommon_UpgradeCard.png");
    upgradeManager->card_textures[RARITY_RARE]     = IMG_LoadTexture(renderer, "assets/images/T_Rare_UpgradeCard.png");
    upgradeManager->card_textures[RARITY_EPIC]     = IMG_LoadTexture(renderer, "assets/images/T_Epic_UpgradeCard.png");
    upgradeManager->card_textures[RARITY_HOLY_C]   = IMG_LoadTexture(renderer, "assets/images/T_HolyC_UpgradeCard.png");

    int card_w = 220;
    int card_h = 320;
    int gap = 40;
    int total_w = 3 * card_w + 2 * gap;
    int start_x = (1280 - total_w) / 2;
    int start_y = (720 - card_h) / 2;

    for (int i = 0; i < 3; i++) {
        upgradeManager->card_rects[i].x = start_x + i * (card_w + gap);
        upgradeManager->card_rects[i].y = start_y;
        upgradeManager->card_rects[i].w = card_w;
        upgradeManager->card_rects[i].h = card_h;
    }
}

float get_drop_chance_by_rarity(Rarity rarity) {
    switch(rarity) {
        case RARITY_COMMON: return 50.0f;
        case RARITY_UNCOMMON: return 25.0f;
        case RARITY_RARE: return 15.0f;
        case RARITY_EPIC: return 8.0f;
        case RARITY_HOLY_C: return 2.0f;
        default: return 0.0f;
    }
}

void upgrade_roll_offers(UpgradeManager *upgradeManager) {
    for (size_t i = 0; i < 3; i++)  {
        int candidate = 0;
        bool duplicate;
        int attempts = 0;

        do {
            duplicate = false;
            candidate = rand() % UPGRADE_COUNT;
            attempts++;
            for (size_t j = 0; j < i; j++) {
                if (upgradeManager->offered[j].type == upgradeManager->upgradePool[candidate].type) {
                    duplicate = true;
                    break;
                }
            }
        } while(duplicate && attempts < 100);
            upgradeManager->offered[i] = upgradeManager->upgradePool[candidate];
        }
}

void upgrade_apply(Upgrade* upgrade, Player* player) {
    switch(upgrade->type) {
        case UPGRADE_DAMAGE:

            break;


        case UPGRADE_HEALTH:

            break;

        case UPGRADE_SPEED:

            break;
    }
}

bool upgrade_update(UpgradeManager *upgradeManager, Player *player, float deltaTime, int screen_w, int screen_h) {
    if (!upgradeManager->pickup_active) {
        upgradeManager->spawn_timer += deltaTime;
        if (upgradeManager->spawn_timer >= upgradeManager->spawn_interval) {
            upgradeManager->pickup_active = true;
            upgradeManager->spawn_timer = 0.0f;
            upgradeManager->pickup_pos.x = 100.0f + (float)(rand() % (screen_w - 200));
            upgradeManager->pickup_pos.y = 100.0f + (float)(rand() % (screen_h - 200));

        }
        return false;
    }

    float dX = (player->position.x + player->size.x * 0.5f) - upgradeManager->pickup_pos.x;
    float dY = (player->position.y + player->size.y * 0.5f) - upgradeManager->pickup_pos.y;
    float distance = sqrtf(dX * dX + dY * dY);
    float player_radius = player->size.x * 0.4f;

    if (distance <= upgradeManager->pickup_radius + player_radius) {
        upgradeManager->pickup_active = false;
        upgrade_roll_offers(upgradeManager);
        return true;
    }
    return false;
}

void upgrade_render_pickup(UpgradeManager *upgradeManager, SDL_Renderer *renderer) {
    if (!upgradeManager->pickup_active) return;

    int width = 48;
    int height = 48;
    SDL_Rect dest = {
        (int)(upgradeManager->pickup_pos.x - width * 0.5f),
        (int)(upgradeManager->pickup_pos.y - height * 0.5f),
        width,
        height
    };

    if (upgradeManager->pickup_texture != NULL) {
        SDL_RenderCopy(renderer, upgradeManager->pickup_texture, NULL, &dest);
    } else {
        SDL_SetRenderDrawColor(renderer, 0, 255, 255, 255);
        SDL_RenderFillRect(renderer, &dest);
    }
}

void upgrade_render_cards(UpgradeManager *upgradeManager, SDL_Renderer *renderer, int screen_w, int screen_h) {
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 180);
    SDL_Rect overlay = {0, 0, screen_w, screen_h};
    SDL_RenderFillRect(renderer, &overlay);

    for (size_t i = 0; i < 3; i++) {
        Upgrade* upgrade = &upgradeManager->offered[i];
        SDL_Rect* rect = &upgradeManager->card_rects[i];
        SDL_Texture* texture = upgradeManager->card_textures[upgrade->rarity];

        if (texture != NULL) {
            SDL_RenderCopy(renderer, texture, NULL, rect);
        } else {
            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
            SDL_RenderFillRect(renderer, rect);
        }
    }
}
