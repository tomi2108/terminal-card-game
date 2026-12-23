#include "src/ui/components/card.h"
#include "src/ui/assets/element.h"
#include "src/ui/common.h"
#include <raylib.h>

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

void draw_card(Rectangle bounds, float scale, const Card card) {
  bounds.x += bounds.width / 2.0f;
  bounds.y += bounds.height / 2.0f;

  bounds.width *= scale;
  bounds.height *= scale;

  bounds.x -= bounds.width / 2.0f;
  bounds.y -= bounds.height / 2.0f;

  DrawRectangleRounded(bounds, 0.08f, 8, (Color){35, 38, 48, 255});
  DrawRectangleRoundedLinesEx(bounds, 0.08f, 8, 2, RAYWHITE);

  float padding = 16 * scale;
  float font_size = 30 * scale;
  float spacing = 1 * scale;

  float title_max_width = bounds.width - padding * 2 - 45 * scale;

  draw_wrapped_text(FONT_TITLE, card.name,
                    (Vector2){bounds.x + padding, bounds.y + padding},
                    title_max_width, font_size, spacing, RAYWHITE);

  Texture2D *icon = element_get_icon(card.element);
  float icon_scale = 0.15 * scale;
  Vector2 icon_position = {
      .x = bounds.x + bounds.width - padding - icon->width * icon_scale,
      .y = bounds.y + bounds.height - icon->height * icon_scale - padding,
  };
  element_icon_draw(card.element, icon_position, icon_scale);

  DrawTextEx(
      *font_get(FONT_BODY), TextFormat("%d", card.cost),
      (Vector2){bounds.x + bounds.width - 35 * scale, bounds.y + padding},
      font_size, spacing, GOLD);

  draw_wrapped_text(FONT_BODY, card.description,
                    (Vector2){bounds.x + padding, bounds.y + 20 + 75 * scale},
                    bounds.width - padding * 2, 28 * scale, spacing, LIGHTGRAY);
}

void card_view_update(CardView *view, const Card *card) {
  view->selected = false;
  view->hovered = CheckCollisionPointRec(GetMousePosition(), view->bounds);
  view->selected = view->hovered && IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
}

void card_view_draw(CardView *view, const Card *card) {
  draw_card(view->bounds, view->hovered ? 1.4f : 1.0f, *card);
}
