#include "player.h"
#include "deck.h"
#include <math.h>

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
      deck_recycle(&player->deck, player->discard, &player->discard_count);

    if (deck_is_empty(&player->deck))
      return;

    Card card = deck_draw(&player->deck);
    if (!card.id)
      return;
    player->hand[player->hand_count++] = card;
  }
}

void player_start_combat(Player *player) {
  player->hand = calloc(HAND_MAX_SIZE, sizeof(Card));
  player->discard = calloc(DECK_LENGTH, sizeof(Card));
  player->hand_count = 0;
  player->discard_count = 0;
  int amount = STARTING_CARDS - 1 < player->deck.count ? STARTING_CARDS - 1
                                                       : player->deck.count;
  player_draw(player, amount);
}

void player_start_turn(Player *player) {
  player_draw(player, 1);
  player->energy = player->max_energy;
}

void player_discard_card(Player *player, int card_index) {
  player->discard[player->discard_count++] = player->hand[card_index];

  for (int i = card_index; i < player->hand_count - 1; i++)
    player->hand[i] = player->hand[i + 1];

  player->hand_count--;
  player->hand[player->hand_count] = (Card){0};
}

void player_destroy(Player *player) {
  if (!player)
    return;
  for (int i = 0; i < player->hand_count; i++)
    card_destroy(&player->hand[i]);
  for (int i = 0; i < player->discard_count; i++)
    card_destroy(&player->discard[i]);
  free(player->hand);
  free(player->discard);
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
};
