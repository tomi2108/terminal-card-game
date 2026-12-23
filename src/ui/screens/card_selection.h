#pragma once

#include "src/card.h"
#include "src/player.h"
#include "src/ui/components/card.h"

typedef struct {
  Card *cards;
  CardView *card_views;
} CardSelectionView;

typedef struct Game Game;
void card_selection_start(Game *game);
