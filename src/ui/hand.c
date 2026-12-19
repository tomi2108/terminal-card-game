#include "src/ui/hand.h"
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

void hand_view_sync(HandView *view, const Card *hand) {
  int count = arr_len(hand);
  int view_count = arr_len(view->cards);
  if (count == view_count)
    return;
  arr_free(view->cards);
  for (int i = 0; i < count; i++) {
    arr_push(view->cards, hand_view_create_card(i, count));
  }
}

HandView hand_view_init(const Card *hand) {
  HandView view = {.selected_card = -1};
  hand_view_sync(&view, hand);
  return view;
}

void hand_view_update(HandView *view, const Card *hand) {
  hand_view_sync(view, hand);
  view->selected_card = -1;

  for (int i = 0; i < arr_len(view->cards); i++) {
    card_view_update(&view->cards[i], &hand[i]);

    if (view->cards[i].selected)
      view->selected_card = i;
  }
}

void hand_view_draw(HandView *view, const Card *hand) {
  for (int i = 0; i < arr_len(view->cards); i++)
    if (!view->cards[i].hovered)
      card_view_draw(&view->cards[i], &hand[i]);

  for (int i = 0; i < arr_len(view->cards); i++)
    if (view->cards[i].hovered)
      card_view_draw(&view->cards[i], &hand[i]);
}

void hand_view_destroy(HandView *view) { arr_free(view->cards); }
