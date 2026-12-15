#include "combat.h"
#include "data.h"
#include "player.h"
#include "ui.h"
#include <stdio.h>

void show_defeat() { printf("You lost... \n"); }
void init() { data_manager_init(); }

int main(void) {
  init();
  int count = data_manager_get_cards_count();
  Card *cards = data_manager_get_cards();
  printf("count: %d\n", count);
  for (int i = 0; i < count; i++) {
    Card card = cards[i];
    printf("%d\n", card.element);
  }

  // int defeated = 0;
  // Player player = get_player();
  // Entity enemy = get_enemy();
  //
  // CombatPhase phase = TURN_PLAYER;
  // player_start_combat(&player);
  //
  // while (!defeated) {
  //   ui_show(player, enemy);
  //   switch (phase) {
  //   case TURN_PLAYER:
  //     player_turn(ui_input(), &player, &enemy);
  //     break;
  //   case TURN_ENEMIES:
  //     enemy_turn(&player.entity);
  //     break;
  //   case TURN_VICTORY:
  //     victory(&enemy);
  //     phase = TURN_PLAYER;
  //     continue;
  //   case TURN_DEFEAT:
  //     defeated = 1;
  //     break;
  //   }
  //
  //   if (player.entity.hp <= 0)
  //     phase = TURN_DEFEAT;
  //   else if (enemy.hp <= 0)
  //     phase = TURN_VICTORY;
  //   else if (phase == TURN_ENEMIES)
  //     phase = TURN_PLAYER;
  //   else if (phase == TURN_PLAYER)
  //     phase = TURN_ENEMIES;
  // }
  //
  // if (defeated)
  //   show_defeat();
  //
  // return 0;
  return 0;
}
