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

Player get_initial_player() {
  // TODO: replace for a proper screen
  Element chosen_element = ELEMENT_FIRE;
  Element second_chosen_element = ELEMENT_ICE;
  Player player = get_player(chosen_element, second_chosen_element);
  player.deck = deck_get_starter(chosen_element, second_chosen_element);
  return player;
}

Enemy *get_random_wave(void) {
  // TODO: replace when we have multiple combats
  EnemyDefinition *definitions = data_manager_get_enemies();
  int definitions_count = data_manager_get_enemies_count();

  Enemy *wave = NULL;
  int enemy_count = (rand() % 3) + 1;
  for (int i = 0; i < enemy_count; i++) {
    int enemy = rand() % definitions_count;
    arr_push(wave, enemy_init(&definitions[enemy]));
  }
  return wave;
}

Game game_init(void) {
  Game game = {.running = true};
  game.player = get_initial_player();
  game.screen = SCREEN_TITLE;
  game.title_screen_view = init_title_screen();
  return game;
}

void game_start_combat(Game *game) {
  game->screen = SCREEN_COMBAT;
  game->combat = combat_start(&game->player, get_random_wave());
  game->combat_view = combat_view_init(&game->combat);
}

void game_update(Game *game, float delta_time) {
  if (IsKeyPressed(KEY_Q)) {
    game->running = false;
    return;
  }

  if (game->screen == SCREEN_TITLE)
    update_title_screen(&game->title_screen_view);

  if (game->title_screen_view.play_button_clicked) {
    game->title_screen_view.play_button_clicked = false;
    game_start_combat(game);
  }

  if (game->screen == SCREEN_COMBAT) {
    combat_view_update(&game->combat_view, &game->player, &game->combat,
                       delta_time);
    if (combat_won(&game->combat)) {
      game->card_selection_view = card_selection_view_init(&game->player);
      game->screen = SCREEN_CARD_SELECTION;
    }
  }

  if (game->screen == SCREEN_CARD_SELECTION) {
    card_selection_view_update(&game->card_selection_view);
    if (game->card_selection_view.selected != -1) {
      deck_add(
          &game->player.deck,
          game->card_selection_view.cards[game->card_selection_view.selected]);
      game_start_combat(game);
      card_selection_view_destroy(&game->card_selection_view);
    }
  }
}

void game_draw(Game *game, float delta_time) {
  (void)delta_time;

  if (game->screen == SCREEN_TITLE)
    draw_title_screen(&game->title_screen_view);

  if (game->screen == SCREEN_COMBAT)
    combat_view_draw(&game->combat_view, &game->player, &game->combat);

  if (game->screen == SCREEN_CARD_SELECTION)
    card_selection_view_draw(&game->card_selection_view);
}

void game_destroy(Game *game) {
  player_destroy(&game->player);
  combat_view_destroy(&game->combat_view);
}
