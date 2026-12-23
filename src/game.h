#pragma once

#include "src/combat.h"
#include "src/player.h"
#include "src/ui/card_selection.h"
#include "src/ui/combat.h"
#include "src/ui/title.h"
#include <stdbool.h>

#include <raylib.h>

typedef enum {
  SCREEN_TITLE,
  SCREEN_COMBAT,
  SCREEN_CARD_SELECTION,
} Screen;

typedef struct {
  bool running;
  Player player;
  Combat combat;
  Screen screen;
  CombatView combat_view;
  TitleScreenView title_screen_view;
  CardSelectionView card_selection_view;
} Game;

Game game_init(void);
void game_update(Game *game, float delta_time);
void game_draw(Game *game, float delta_time);
void game_destroy(Game *game);
