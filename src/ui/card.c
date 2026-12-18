#include "src/ui/card.h"

#define CARD_WIDTH 180
#define CARD_HEIGHT 260
#define CARD_PADDING 12

void card_draw(Card card, Vector2 position) {
  Rectangle bounds = {.x = position.x,
                      .y = position.y,
                      .width = CARD_WIDTH,
                      .height = CARD_HEIGHT};

  DrawRectangleRounded(bounds, 0.08f, 8, (Color){35, 38, 48, 255});
  DrawRectangleRoundedLinesEx(bounds, 0.08f, 8, 2, RAYWHITE);

  DrawText(card.name, bounds.x + CARD_PADDING, bounds.y + CARD_PADDING, 20,
           RAYWHITE);

  DrawText(TextFormat("%d", card.cost), bounds.x + CARD_WIDTH - 30,
           bounds.y + CARD_PADDING, 24, GOLD);

  DrawText(card.description, bounds.x + CARD_PADDING, bounds.y + 65, 16,
           LIGHTGRAY);
}
