#include "ui.h"

void clear_screen(void) { printf("\033[2J\033[H"); }

void ui_show(Player player, Entity enemy) {
  clear_screen();
  printf("PLAYER: %s        ENEMY: %s\n", player.entity.name, enemy.name);
  printf("\n");
  printf("HP: %d/%d         HP: %d/%d\n", player.entity.hp,
         player.entity.max_hp, enemy.hp, enemy.max_hp);
  printf("Choose a card [1-4]: ");
}

char ui_input(void) {
  char input;
  scanf(" %c", &input);
  return input;
}

// void show_ui() {
//   printf("+------------------------------------------------+");
//   printf("|                 DUNGEON FLOOR 3                |");
//   printf("+------------------------------------------------+");
//   printf("|                                                |");
//   printf("|                  [ SKELETON ]                  |");
//   printf("|                  HP: 24 / 40                   |");
//   printf("|                  Intent: ATTACK 8              |");
//   printf("|                                                |");
//   printf("|  Player HP: 42/60          Energy: 3/3         |");
//   printf("|                                                |");
//   printf("+------------------------------------------------+");
//   printf("|                    YOUR HAND                   |");
//   printf("|                                                |");
//   printf("|  [1] STRIKE       [2] DEFEND      [3] FIREBALL |");
//   printf("|      DMG: 6           BLK: 5          DMG: 12  |");
//   printf("|                                                |");
//   printf("|  [4] DASH         [5] HEAL                       |");
//   printf("|      BLK: 3           HP: +5                    |");
//   printf("+------------------------------------------------+");
//   printf("| [D] Draw Pile: 12  [G] Discard: 4              |");
//   printf("| Select card (1-5) or [E] End Turn              |");
//   printf("+------------------------------------------------+");
// }
