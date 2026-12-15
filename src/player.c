#include "player.h"

Player get_player(void) {
  Entity entity = {.alive = true,
                   .energy = 3,
                   .max_energy = 3,
                   .hp = 50,
                   .max_hp = 50,
                   .name = "Tomi"};

  return (Player){.entity = entity};
}

void player_draw(Player *player) {
  Card card = deck_draw(&player->deck);
  player->hand[player->hand_count] = card;
  player->hand_count++;
  if (deck_is_empty(&player->deck))
    deck_reset(&player->deck);
}

void player_start_combat(Player *player) {
  deck_reset(&player->deck);
  for (int i = 0; i < STARTING_CARDS; i++)
    player_draw(player);
}

void player_start_turn(Player *player) { player_draw(player); }
