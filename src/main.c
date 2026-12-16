#include "combat.h"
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

int main(void) {
  init();

  Element chosen_element = ELEMENT_FIRE;

  Player player = get_player();

  player.deck = deck_get_starter(chosen_element);

  EnemyDefinition *definitions = data_manager_get_enemies();

  Enemy *enemies = NULL;
  arr_push(enemies, enemy_init(&definitions[0]));
  arr_push(enemies, enemy_init(&definitions[0]));

  Combat combat;
  combat_start(&combat, &player, enemies);

  ui_init();

  while (combat.phase != TURN_VICTORY && combat.phase != TURN_DEFEAT) {
    CombatAction action = {0};
    if (combat.phase == TURN_PLAYER)
      action = ui_get_input();
    combat_turn(&combat, &player, action);
    ui_draw(&player, &combat);
  }

  ui_close();
  player_destroy(&player);
  return 0;
}
