#include "player.h"
#include "da.h"
#include "deck.h"
#include "entity.h"
#include "src/element.h"
#include "status.h"

Player get_player(Element e1, Element e2) {
  Entity entity = {
      .id = 0,
      .alive = true,
      .hp = 500,
      .max_hp = 500,
      .name = "Tomi",
  };
  return (Player){
      .element1 = e1,
      .element2 = e2,
      .entity = entity,
      .energy = 500,
      .max_energy = 500,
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

void player_end_combat(Player *player) { status_cleanse_all(&player->entity); }

void player_start_combat(Player *player) {
  if (player->hand) {
    while (arr_len(player->hand) > 0)
      player_discard_card(player, 0);
    deck_recycle(&player->deck, player->discard);
  }

  int amount = STARTING_CARDS - 1;
  player_draw(player, amount);
}

void player_start_turn(Player *player) {
  player_draw(player, 1);
  player->energy = player->max_energy;
  player->entity.aura = ELEMENT_NONE;
}

void player_end_turn(Player *player) {
  resolve_passive_statuses(&player->entity);
}

void player_discard_card(Player *player, int card_index) {
  arr_push(player->discard, player->hand[card_index]);
  arr_remove(player->hand, card_index);
}

void player_destroy(Player *player) {
  if (!player)
    return;
  arr_free(player->hand);
  arr_free(player->discard);
  deck_destroy(&player->deck);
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
