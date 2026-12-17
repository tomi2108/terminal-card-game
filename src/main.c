#include "combat.h"
#include "da.h"
#include "data.h"
#include "deck.h"
#include "enemy.h"
#include "player.h"
#include "ui.h"

#include <raylib.h>
#include <stdlib.h>
#include <time.h>

static void init(void) {
  srand((unsigned int)time(NULL));
  data_manager_init();
}

bool run_combat(Combat *combat, Player *player, Enemy *enemies) {
  combat_start(combat, player, enemies);
  while (!combat_ended(combat)) {
    CombatAction action = {0};
    if (combat->phase == TURN_PLAYER)
      action = ui_get_action(player, combat);
    combat_turn(combat, player, action);
    ui_draw(player, combat);
  }
  return combat_won(combat);
}

int main(void) {
  init();
  ui_init();

  Element chosen_element = ELEMENT_GRASS;
  Element second_chosen_element = ELEMENT_FIRE;

  Player player = get_player();
  player.deck = deck_get_starter(chosen_element, second_chosen_element);

  EnemyDefinition *definitions = data_manager_get_enemies();
  Enemy *wave1 = NULL;
  arr_push(wave1, enemy_init(&definitions[0]));
  arr_push(wave1, enemy_init(&definitions[0]));

  Combat combat;
  bool won = run_combat(&combat, &player, wave1);

  if (won) {
    arr_free(wave1);
    Enemy *wave2 = NULL;
    arr_push(wave2, enemy_init(&definitions[0]));
    run_combat(&combat, &player, wave2);
  }

  ui_close();
  player_destroy(&player);
  return 0;
}
