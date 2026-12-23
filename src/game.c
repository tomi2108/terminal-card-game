#include "game.h"
#include "da.h"
#include "src/combat.h"
#include "src/deck.h"
#include "src/ui/card_selection.h"
#include "src/ui/combat.h"
#include "src/ui/fonts.h"
#include "ui/title.h"
#include <raylib.h>
#include <stdlib.h>

Player get_initial_player(void) {
  // TODO: replace for a proper screen
  Element chosen_element = ELEMENT_FIRE;
  Element second_chosen_element = ELEMENT_ICE;
  Player player = get_player(chosen_element, second_chosen_element);
  player.deck = deck_get_starter(chosen_element, second_chosen_element);
  return player;
}

Game game_init(void) {
  Game game = {.running = true};
  game.player = get_initial_player();
  title_screen_start(&game);
  return game;
}

void game_destroy(Game *game) { player_destroy(&game->player); }

void game_update(Game *game) {
  Screen current = game->screen[arr_len(game->screen) - 1];
  if (current.update)
    current.update(&current, game);
}

void game_draw(Game *game) {
  Screen current = game->screen[arr_len(game->screen) - 1];
  if (current.render)
    current.render(&current, game);
}
