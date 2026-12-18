#pragma once

#include "src/combat.h"
#include "src/player.h"
#include "src/ui/hand.h"

typedef struct {
  HandView hand;
} CombatView;

CombatView combat_view_init(Player *player, Combat *combat);
void combat_view_draw(CombatView *view, Player *player, Combat *combat);
void combat_view_update(CombatView *view, Player *player, Combat *combat);
void combat_view_destroy(CombatView *view);
