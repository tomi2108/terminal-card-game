#include "src/ui/hand.h"
#include <raylib.h>

HandView hand_view_init(const Card *hand) {
  HandView view = {0};
  float cw = (CARD_WIDTH + CARD_WIDTH / 6);
  float width = cw * arr_len(hand);

  for (int i = 0; i < arr_len(hand); i++) {
    Vector2 pos = {
        .x = GetScreenWidth() / 2.0 - width / 2.0 + cw * i,
        .y = GetScreenHeight() - CARD_HEIGHT - 100,
    };
    CardView card = card_view_init(pos);
    arr_push(view.cards, card);
  }
  return view;
}

void hand_view_update(HandView *view, const Card *hand) {
  for (int i = 0; i < arr_len(view->cards); i++)
    card_view_update(&view->cards[i], &hand[i]);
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
