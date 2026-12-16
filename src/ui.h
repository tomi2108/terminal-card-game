#pragma once

#include "card.h"
#include "combat.h"
#include "player.h"

void ui_init(void);
void ui_close(void);
void ui_draw(Player *player, Combat *combat);

CombatAction ui_get_action(Player *player, Combat *combat);
