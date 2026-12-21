#pragma once

#include "src/combat.h"
#include "src/player.h"
#include "src/ui/enemy.h"
#include "src/ui/hand.h"

typedef enum {
  COMBAT_VIEW_MODE_CARD_SELECT,
  COMBAT_VIEW_MODE_ENEMY_SELECT,
} CombatViewMode;

typedef struct {
  HandView hand;
  CombatViewMode mode;
  int target;
  EnemyView *enemy_views;
} CombatView;

CombatView combat_view_init(Combat *combat);
void combat_view_draw(CombatView *view, Player *player, Combat *combat);
void combat_view_update(CombatView *view, Player *player, Combat *combat);
void combat_view_destroy(CombatView *view);
