#include "game.h"
#include "src/combat.h"
#include "src/player.h"
#include "src/ui/combat.h"
#include <raylib.h>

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
  combat_start(&game.combat, &game.player, get_initial_wave());
  return game;
}

CombatAction ui_get_action(Player player, Combat combat) {
  return (CombatAction){0};
}

void game_update(Game *game, float delta_time) {
  (void)delta_time;

  if (IsKeyPressed(KEY_ESCAPE)) {
    game->running = false;
    return;
  }

  CombatAction action = {0};
  if (game->combat.phase == TURN_PLAYER) {
    CombatAction action = ui_get_action(game->player, game->combat);
    combat_turn(&game->combat, &game->player, action);
  } else
    combat_turn(&game->combat, &game->player, (CombatAction){0});
}

void game_draw(Game *game) {
  BeginDrawing();

  ClearBackground((Color){20, 22, 28, 255});

  if (combat_ended(&game->combat)) {
    DrawText(combat_won(&game->combat) ? "VICTORY" : "DEFEAT", 40, 40, 32,
             RAYWHITE);
  } else
    combat_draw(game->player, game->combat);

  EndDrawing();
}

void game_destroy(Game *game) {
  player_destroy(&game->player);
  CloseWindow();
}
