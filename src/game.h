#pragma once

#include "src/combat.h"
#include "src/player.h"
#include "src/ui/combat.h"
#include <stdbool.h>

#include <raylib.h>

typedef struct {
  bool running;
  Player player;
  Combat combat;
  CombatView combat_view;
} Game;

Game game_init(void);
void game_update(Game *game, float delta_time);
void game_draw(Game *game, float delta_time);
void game_destroy(Game *game);
