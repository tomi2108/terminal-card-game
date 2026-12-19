#pragma once

#include "da.h"
#include "src/card.h"
#include "src/ui/card.h"

typedef struct {
  CardView *cards;
  int selected_card;
} HandView;

HandView hand_view_init(const Card *hand);
void hand_view_update(HandView *view, const Card *hand);
void hand_view_draw(HandView *view, const Card *hand);
void hand_view_destroy(HandView *view);
