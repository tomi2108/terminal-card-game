#pragma once

#include "card.h"
#include "deck.h"
#include "entity.h"

#define STARTING_CARDS 4

typedef struct Player {
  int energy;
  int max_energy;
  Entity entity;

  Deck deck;
  Card *hand;
  Card *discard;
} Player;

Player get_player(void);

void player_draw(Player *player, int amount);
void player_discard_card(Player *player, int card_index);

void player_start_combat(Player *player);
void player_end_combat(Player *player);
void player_start_turn(Player *player);
void player_end_turn(Player *player);
void player_destroy(Player *player);
void player_gain_energy(Player *player, int energy);
void player_deduct_energy(Player *player, int energy);
