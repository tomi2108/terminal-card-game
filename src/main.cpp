#include "enemy.hpp"
#include "player.hpp"
#include "ui.hpp"

int main() {
  Player *player = new Player();
  Enemy *enemy = new Enemy();

  while (true) {
    clear_screen();
    show_ui(*player, *enemy);

    char input = wait_for_input();
    if (input >= '1' && input <= '4')
      player->use_card(input - '1', enemy);

    player->end_of_turn();

    if (enemy->hp <= 0) {
      player->level_up();
      delete enemy;
      enemy = new Enemy();
    }
  }

  delete player;
  delete enemy;
  return 0;
}
