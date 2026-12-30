#ifndef UPGRADE_HEADER_H
#define UPGRADE_HEADER_H
#include <SDL2/SDL.h>
#include <stdbool.h>
#include "vector2d.h"

#define UPGRADE_COUNT 6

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
    UPGRADE_SPEED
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
   SDL_Rect card_rects[3];

    Vector2D pickup_pos;
    float pickup_radius;
    bool pickup_active;
    float spawn_timer;
    float spawn_interval;

} UpgradeManager;


float get_drop_chance_by_rarity(Rarity rarity);
void upgrade_init(UpgradeManager* upgradeManager);

#endif
