#include "ui.hpp"
#include "cstdio"

void clear_screen() { printf("\033[2J\033[H"); }

void show_ui(Player player, Enemy enemy) {
  printf("PLAYER: %s        ENEMY: %s\n", player.name, enemy.name);
  printf("\n");
  printf("HP: %d/%d         HP: %d/%d\n", player.hp, player.max_hp(), enemy.hp,
         enemy.max_hp());
}

char wait_for_input() {
  printf("Choose a card [1-4]: ");
  char input;
  scanf(" %c", &input);
  return input;
}
