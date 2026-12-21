#pragma once

#include "src/card.h"
#include <raylib.h>

#define CARD_WIDTH 210
#define CARD_HEIGHT 300

typedef struct {
  const Card *card;
  Rectangle bounds;
  bool hovered;
  bool selected;
} CardView;

CardView card_view_init(Vector2 position);
void card_view_update(CardView *view, const Card *card);
void card_view_draw(CardView *view, const Card *card);

void draw_card(Rectangle bounds, float scale, const Card card);
