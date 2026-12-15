#include "combat.h"
#include "data.h"
#include "deck.h"
#include "player.h"
#include "ui.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void show_defeat() { printf("You lost... \n"); }
void init() {
  srand((unsigned int)time(NULL));
  data_manager_init();
}

int main(void) {
  init();
  Element chosen_element = ELEMENT_FIRE;
  Player player = get_player();
  player.deck = deck_get_starter(chosen_element);

  Entity enemies[] = {
      get_enemy(),
      get_enemy(),
  };

  printf("NAME: %s", player.deck.cards[0].name);
  fflush(stdout);
  Combat combat;
  combat_start(&combat, &player, enemies, 2);

  char input;
  while (combat.phase != TURN_VICTORY && combat.phase != TURN_DEFEAT) {
    ui_show(&player, &combat);
    if (combat.phase == TURN_PLAYER) {
      input = ui_input();
    }
    combat_turn(&combat, &player, input);
  }

  return 0;
}
