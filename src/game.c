#include "game.h"
#include "src/ui/combat.h"

Player get_initial_player() {
  // TODO: replace for a proper screen
  Element chosen_element = ELEMENT_GRASS;
  Element second_chosen_element = ELEMENT_FIRE;
  Player player = get_player();
  player.deck = deck_get_starter(chosen_element, second_chosen_element);
  return player;
}

Enemy *get_initial_wave(void) {
  // TODO: replace when we have multiple combats
  EnemyDefinition *definitions = data_manager_get_enemies();
  Enemy *wave1 = NULL;
  arr_push(wave1, enemy_init(&definitions[0]));
  arr_push(wave1, enemy_init(&definitions[0]));
  return wave1;
}

Game game_init(void) {
  InitWindow(1920, 1080, "Terminal Card Game");
  SetTargetFPS(60);
  Game game = {
      .running = true,
      .player = get_initial_player(),
  };
  game.combat = combat_start(&game.player, get_initial_wave());
  game.combat_view = combat_view_init(&game.player, &game.combat);
  return game;
}

void game_update(Game *game, float delta_time) {
  (void)delta_time;
  if (IsKeyPressed(KEY_ESCAPE)) {
    game->running = false;
    return;
  }
  combat_view_update(&game->combat_view, &game->player, &game->combat);
}

void game_draw(Game *game, float delta_time) {
  (void)delta_time;
  BeginDrawing();

  ClearBackground((Color){20, 22, 28, 255});

  if (combat_ended(&game->combat)) {
    DrawText(combat_won(&game->combat) ? "VICTORY" : "DEFEAT", 40, 40, 32,
             RAYWHITE);
  } else
    combat_view_draw(&game->combat_view, &game->player, &game->combat);

  EndDrawing();
}

void game_destroy(Game *game) {
  player_destroy(&game->player);
  combat_view_destroy(&game->combat_view);
  CloseWindow();
}
