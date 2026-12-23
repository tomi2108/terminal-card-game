#pragma once

#include "src/combat.h"
#include "src/player.h"
#include "src/ui/screen.h"
#include "src/ui/screens/title.h"
#include <stdbool.h>

#include <raylib.h>

typedef struct Game {
  bool running;
  float delta_time;

  Player player;

  Screen *screen;
} Game;

Game game_init(void);
void game_update(Game *game);
void game_draw(Game *game);
void game_destroy(Game *game);
