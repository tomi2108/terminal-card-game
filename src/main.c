#include "combat.h"
#include "ui.h"

int main(void) {
  CombatPhase phase = TURN_PLAYER;

  Entity player = get_player();
  Entity enemy = get_enemy();

  while (1) {
    ui_show(player, enemy);
    switch (phase) {
    case TURN_PLAYER:
      player_turn(ui_input(), &enemy);
      break;
    case TURN_ENEMIES:
      enemy_turn(&player);
      break;
    case TURN_VICTORY:
      victory(&enemy);
      phase = TURN_PLAYER;
      continue;
    case TURN_DEFEAT:
      defeat(&player);
      phase = TURN_PLAYER;
      continue;
    }

    if (player.hp <= 0)
      phase = TURN_DEFEAT;
    else if (enemy.hp <= 0)
      phase = TURN_VICTORY;
    else if (phase == TURN_ENEMIES)
      phase = TURN_PLAYER;
    else if (phase == TURN_PLAYER)
      phase = TURN_ENEMIES;
  }
  return 0;
}
