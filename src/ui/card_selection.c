#include "src/ui/card_selection.h"
#include "da.h"
#include "src/card.h"
#include "src/player.h"
#include "src/ui/card.h"
#include <raylib.h>

#define OFFERED_CARDS_PER_ELEMENT 2

CardSelectionView card_selection_view_init(Player *player) {
  CardSelectionView view = {.cards = NULL, .card_views = NULL, .selected = -1};
  int spacing = 20;

  int total_cards = OFFERED_CARDS_PER_ELEMENT * 2;
  int total_width = total_cards * CARD_WIDTH + (total_cards - 1) * spacing;

  float start_x = (GetScreenWidth() - total_width) / 2.0f;
  float start_y = (GetScreenHeight() - CARD_HEIGHT) / 2.0f;

  for (int i = 0; i < OFFERED_CARDS_PER_ELEMENT; i++) {
    arr_push(view.cards, get_random_card(player->element1));
    arr_push(view.cards, get_random_card(player->element2));
  }

  for (int i = 0; i < total_cards; i++) {
    Vector2 pos = {start_x + i * (CARD_WIDTH + spacing), start_y};
    arr_push(view.card_views, card_view_init(pos));
  }

  return view;
}

void card_selection_view_draw(CardSelectionView *view) {
  for (int i = 0; i < arr_len(view->cards); i++)
    card_view_draw(&view->card_views[i], &view->cards[i]);
}

void card_selection_view_update(CardSelectionView *view) {
  for (int i = 0; i < arr_len(view->cards); i++) {
    card_view_update(&view->card_views[i], &view->cards[i]);
    if (view->card_views[i].selected)
      view->selected = i;
  }
}

void card_selection_view_destroy(CardSelectionView *view) {
  arr_free(view->cards);
  arr_free(view->card_views);
}
