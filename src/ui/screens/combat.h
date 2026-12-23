#pragma once

#include "src/combat.h"
#include "src/player.h"
#include "src/ui/combat_event.h"
#include "src/ui/components/hand.h"
#include "src/ui/enemy.h"

typedef enum {
  COMBAT_VIEW_MODE_CARD_SELECT,
  COMBAT_VIEW_MODE_ENEMY_SELECT,
} CombatViewMode;

typedef struct {
  HandView hand;
  CombatViewMode mode;
  int target;
  CombatEventView *event_views;
  EnemyView *enemy_views;
} CombatView;

typedef struct Game Game;
void combat_screen_start(Game *game);
