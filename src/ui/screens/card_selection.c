#include "src/ui/screens/card_selection.h"
#include "da.h"
#include "src/card.h"
#include "src/game.h"
#include "src/player.h"
#include "src/ui/components/card.h"
#include "src/ui/screen.h"
#include "src/ui/screens/combat.h"
#include <raylib.h>

#define OFFERED_CARDS_PER_ELEMENT 2

static void on_enter(Screen *self, Game *game) {
  Player *player = &game->player;

  self->ctx = malloc(sizeof(CardSelectionView));
  CardSelectionView *view = self->ctx;
  view->cards = NULL;
  view->card_views = NULL;

  int spacing = 20;
  int total_cards = OFFERED_CARDS_PER_ELEMENT * 2;
  int total_width = total_cards * CARD_WIDTH + (total_cards - 1) * spacing;

  float start_x = (GetScreenWidth() - total_width) / 2.0f;
  float start_y = (GetScreenHeight() - CARD_HEIGHT) / 2.0f;

  for (int i = 0; i < OFFERED_CARDS_PER_ELEMENT; i++) {
    arr_push(view->cards, get_random_card(player->element1));
    arr_push(view->cards, get_random_card(player->element2));
  }

  for (int i = 0; i < total_cards; i++) {
    Vector2 pos = {start_x + i * (CARD_WIDTH + spacing), start_y};
    arr_push(view->card_views, card_view_init(pos));
  }
}

static void on_leave(Screen *self, Game *game) {
  CardSelectionView *view = self->ctx;
  arr_free(view->cards);
  arr_free(view->card_views);
  free(self->ctx);
}

static void render(Screen *self, Game *game) {
  CardSelectionView *view = self->ctx;
  for (int i = 0; i < arr_len(view->cards); i++)
    card_view_draw(&view->card_views[i], &view->cards[i]);
}

static void update(Screen *self, Game *game) {
  CardSelectionView *view = self->ctx;
  int selected = -1;

  for (int i = 0; i < arr_len(view->cards); i++) {
    card_view_update(&view->card_views[i], &view->cards[i]);
    if (view->card_views[i].selected)
      selected = i;
  }

  if (selected != -1) {
    deck_add(&game->player.deck, view->cards[selected]);
    // current and ended combat
    screen_pop(game);
    screen_pop(game);
    combat_screen_start(game);
  }
}

Screen card_selection_screen = {.update = update,
                                .render = render,
                                .on_leave = on_leave,
                                .on_enter = on_enter};

void card_selection_start(Game *game) {
  screen_push(game, card_selection_screen);
}
