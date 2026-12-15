#include "combat.h"
#include "data.h"
#include "player.h"
#include "ui.h"
#include <stdio.h>

void show_defeat() { printf("You lost... \n"); }
void init() { data_manager_init(); }

int main(void) {
  init();
  Player player = get_player();
  Entity enemies[] = {
      get_enemy(),
      get_enemy(),
  };

  Combat combat;
  combat_start(&combat, &player, enemies, 2);

  while (combat.phase != TURN_VICTORY && combat.phase != TURN_DEFEAT) {
    ui_show(player, enemies[0]);
    combat_turn(&combat, &player, ui_input());
  }

  return 0;
}
