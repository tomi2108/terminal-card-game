#pragma once

#include "da.h"
#include "src/card.h"
#include "src/ui/components/card.h"

typedef struct {
  CardView *cards;
  int selected;
  int preview;
} HandView;

void hand_view_update(HandView *view, const Card *hand);
void hand_view_draw(HandView *view, const Card *hand);

HandView hand_view_init(void);
void hand_view_destroy(HandView *view);
