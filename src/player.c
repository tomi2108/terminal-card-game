#include "player.h"
#include "deck.h"

Player get_player(void) {
  Entity entity = {.alive = true, .hp = 50, .max_hp = 50, .name = "Tomi"};
  return (Player){
      .entity = entity,
      .energy = 3,
      .max_energy = 3,
  };
}

void player_draw(Player *player, int amount) {
  for (int i = 0; i < amount; i++) {
    if (deck_is_empty(&player->deck))
      deck_recycle(&player->deck, player->discard);

    if (deck_is_empty(&player->deck))
      return;

    Card card = deck_draw(&player->deck);
    if (!card.id)
      return;
    arr_push(player->hand, card);
  }
}

void player_start_combat(Player *player) {
  int amount = STARTING_CARDS - 1;
  player_draw(player, amount);
}

void player_start_turn(Player *player) {
  player_draw(player, 1);
  player->energy = player->max_energy;
}

void player_discard_card(Player *player, int card_index) {
  arr_push(player->discard, player->hand[card_index]);
  arr_remove(player->hand, card_index);
}

void player_destroy(Player *player) {
  if (!player)
    return;
  for (int i = 0; i < arr_len(player->hand); i++)
    card_destroy(&player->hand[i]);
  arr_free(player->hand);

  for (int i = 0; i < arr_len(player->discard); i++)
    card_destroy(&player->discard[i]);
  arr_free(player->discard);

  deck_destroy(&player->deck);
  *player = (Player){0};
}

void player_gain_energy(Player *player, int energy) {
  player->energy += energy;
  if (player->energy > player->max_energy)
    player->energy = player->max_energy;
}

void player_deduct_energy(Player *player, int energy) {
  player->energy -= energy;
  if (player->energy < 0)
    player->energy = 0;
}
