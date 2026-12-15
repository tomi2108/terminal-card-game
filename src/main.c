#include "combat.h"
#include "data.h"
#include "deck.h"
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

  Entity enemies[] = {
      get_enemy(),
      get_enemy(),
  };

  Combat combat;
  combat_start(&combat, &player, enemies, 2);

  ui_init();

  while (!WindowShouldClose() && combat.phase != TURN_VICTORY &&
         combat.phase != TURN_DEFEAT) {

    ui_draw(&player, &combat);

    if (combat.phase == TURN_PLAYER) {
      char input = ui_get_input();
      if (input != '\0')
        combat_turn(&combat, &player, input);
    } else
      combat_turn(&combat, &player, '\0');
  }

  ui_close();

  return 0;
}
