#pragma once

#include "combat.h"
#include "player.h"

#include <stdio.h>

void ui_show(Player *player, Combat *combat);
char ui_input(void);
