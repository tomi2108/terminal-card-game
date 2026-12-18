#pragma once

#include "combat.h"
#include "player.h"

#include <stdbool.h>

typedef struct {
  bool running;
  Player player;
  Combat combat;
} Game;

Game game_init(void);
void game_update(Game *game, float delta_time);
void game_draw(Game *game);
void game_destroy(Game *game);
