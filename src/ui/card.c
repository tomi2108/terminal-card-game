#include "src/ui/card.h"
#include "src/ui/common.h"
#include "src/ui/element.h"
#include <raylib.h>

#define CARD_WIDTH 210
#define CARD_HEIGHT 300
#define CARD_PREVIEW_SCALE 1.4f

CardView card_view_init(Vector2 position) {
  return (CardView){
      .bounds =
          {
              .x = position.x,
              .y = position.y,
              .width = CARD_WIDTH,
              .height = CARD_HEIGHT,
          },
  };
}

void card_view_update(CardView *view, const Card *card) {
  view->selected = false;
  view->hovered = CheckCollisionPointRec(GetMousePosition(), view->bounds);
  if (view->hovered && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
    view->selected = true;
  if (view->hovered && IsMouseButtonPressed(MOUSE_RIGHT_BUTTON))
    view->preview = true;
}

void card_view_draw(CardView *view, const Card *card) {
  Rectangle bounds = view->bounds;

  float scale = view->hovered ? CARD_PREVIEW_SCALE : 1.0f;

  bounds.width *= scale;
  bounds.height *= scale;
  bounds.x -= (bounds.width - view->bounds.width) / 2;
  bounds.y -= (bounds.height - view->bounds.height) / 2;

  DrawRectangleRounded(bounds, 0.08f, 8, (Color){35, 38, 48, 255});
  DrawRectangleRoundedLinesEx(bounds, 0.08f, 8, 2, RAYWHITE);

  float padding = 16 * scale;
  float font_size = 30 * scale;
  float spacing = 1 * scale;

  float title_max_width = bounds.width - padding * 2 - 45 * scale;

  draw_wrapped_text(FONT_TITLE, card->name,
                    (Vector2){bounds.x + padding, bounds.y + padding},
                    title_max_width, font_size, spacing, RAYWHITE);

  Texture2D *icon = element_get_icon(card->element);
  float icon_scale = 0.15 * scale;
  Vector2 icon_position = {
      .x = bounds.x + bounds.width - padding - icon->width * icon_scale,
      .y = bounds.y + bounds.height - icon->height * icon_scale - padding,
  };
  element_icon_draw(card->element, icon_position, icon_scale);

  DrawTextEx(
      *font_get(FONT_BODY), TextFormat("%d", card->cost),
      (Vector2){bounds.x + bounds.width - 35 * scale, bounds.y + padding},
      font_size, spacing, GOLD);

  draw_wrapped_text(FONT_BODY, card->description,
                    (Vector2){bounds.x + padding, bounds.y + 20 + 75 * scale},
                    bounds.width - padding * 2, 28 * scale, spacing, LIGHTGRAY);
}
