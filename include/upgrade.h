#ifndef UPGRADE_HEADER_H
#define UPGRADE_HEADER_H
#include <SDL2/SDL.h>
#include <stdbool.h>
#include "SDL_render.h"
#include "vector2d.h"
#include "player.h"

#define UPGRADE_COUNT 5

typedef enum {
  RARITY_COMMON, 
  RARITY_UNCOMMON,
  RARITY_RARE,
  RARITY_EPIC,
  RARITY_HOLY_C
} Rarity;

typedef enum {
    UPGRADE_DAMAGE,
    UPGRADE_HEALTH,   
    UPGRADE_BOUNCE_PROJECTILE,
    UPGRADE_SPEED,
    UPGRADE_THIRD_TEMPLE,
    UPGRADE_COMPILER_OF_HEAVEN
} UpgradeType;

typedef struct {
    char name[64];
    char description[256];
    Rarity rarity;
    SDL_Texture* iconTexture;
    UpgradeType type;
} Upgrade;

typedef struct {
   Upgrade upgradePool[UPGRADE_COUNT];
   Upgrade offered[3];
   SDL_Rect card_rects[5];
   float card_scales[3];
   int hovered_card;
   Vector2D pickup_pos;
   float pickup_radius;
   bool pickup_active;
   float spawn_timer;
   float spawn_interval;
   SDL_Texture* pickup_texture;
   SDL_Texture* card_textures[5];
} UpgradeManager;


float get_drop_chance_by_rarity(Rarity rarity);
void upgrade_init(UpgradeManager* upgradeManager, SDL_Renderer* renderer);
bool upgrade_update(UpgradeManager* upgradeManager, Player* player, float deltaTime, int screen_w, int screen_h);
void upgrade_roll_offers(UpgradeManager* upgradeManager);
void upgrade_apply(Upgrade* upgrade, Player* player);
void upgrade_render_pickup(UpgradeManager* upgradeManager, SDL_Renderer* renderer);
void upgrade_render_cards(UpgradeManager* upgradeManager, SDL_Renderer* renderer, int screen_w, int screen_h);

#endif
