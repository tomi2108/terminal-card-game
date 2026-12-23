#include "src/ui/components/hand.h"
#include "src/ui/components/card.h"
#include <raylib.h>

CardView hand_view_create_card(int index, int count) {
  float spacing = CARD_WIDTH + CARD_WIDTH / 6.0f;
  float width = spacing * count;
  Vector2 pos = {
      .x = GetScreenWidth() / 2.0f - width / 2.0f + spacing * index,
      .y = GetScreenHeight() - CARD_HEIGHT - 100,
  };
  return card_view_init(pos);
}

HandView hand_view_init(void) {
  return (HandView){
      .preview = -1,
      .selected = -1,
  };
}

void hand_view_sync(HandView *view, const Card *hand) {
  view->selected = -1;
  int count = arr_len(hand);
  int view_count = arr_len(view->cards);
  if (count == view_count)
    return;
  arr_free(view->cards);
  for (int i = 0; i < count; i++) {
    arr_push(view->cards, hand_view_create_card(i, count));
  }
}

void hand_view_update(HandView *view, const Card *hand) {
  hand_view_sync(view, hand);

  bool preview_activated = false;
  if (view->preview != -1 && IsMouseButtonPressed(MOUSE_RIGHT_BUTTON)) {
    view->preview = -1;
    preview_activated = true;
  }

  for (int i = 0; i < arr_len(view->cards); i++) {
    card_view_update(&view->cards[i], &hand[i]);

    if (view->cards[i].selected)
      view->selected = i;

    if (!preview_activated && view->preview == -1 && view->cards[i].hovered &&
        IsMouseButtonPressed(MOUSE_RIGHT_BUTTON))
      view->preview = i;
  }
}

void draw_preview(const Card card) {
  Rectangle bounds = {
      .x = (GetScreenWidth() - CARD_WIDTH) / 2.0f,
      .y = (GetScreenHeight() - CARD_HEIGHT) / 2.0f,
      .width = CARD_WIDTH,
      .height = CARD_HEIGHT,
  };

  DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(),
                (Color){0, 0, 0, 128});
  draw_card(bounds, 4.f, card);
}

void hand_view_destroy(HandView *view) { arr_free(view->cards); }

void hand_view_draw(HandView *view, const Card *hand) {
  for (int i = 0; i < arr_len(view->cards); i++)
    if (!view->cards[i].hovered)
      card_view_draw(&view->cards[i], &hand[i]);

  for (int i = 0; i < arr_len(view->cards); i++)
    if (view->cards[i].hovered)
      card_view_draw(&view->cards[i], &hand[i]);

  if (view->preview != -1)
    draw_preview(hand[view->preview]);
}
