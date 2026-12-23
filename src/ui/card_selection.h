#pragma once

#include "src/card.h"
#include "src/player.h"
#include "src/ui/card.h"

typedef struct {
  Card *cards;
  CardView *card_views;
  int selected;
} CardSelectionView;

CardSelectionView card_selection_view_init(Player *player);
void card_selection_view_update(CardSelectionView *view);
void card_selection_view_draw(CardSelectionView *view);
void card_selection_view_destroy(CardSelectionView *view);
