#pragma once

#include "card.h"
#include "deck.h"
#include "entity.h"

#define STARTING_CARDS 4
#define HAND_MAX_SIZE 64

typedef struct Player {
  Deck deck;

  Card *hand;
  int hand_count;

  Card *discard;
  int discard_count;

  Entity entity;
} Player;

Player get_player(void);

void player_draw(Player *player, int amount);
void player_discard_card(Player *player, int card_index);

void player_start_combat(Player *player);
void player_start_turn(Player *player);
void player_destroy(Player *player);
