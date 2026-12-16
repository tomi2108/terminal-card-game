#pragma once

#include "combat.h"
#include "player.h"

void ui_init(void);
void ui_close(void);
void ui_draw(const Player *player, const Combat *combat);
CombatAction ui_get_action(void);
