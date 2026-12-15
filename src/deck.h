#pragma once

#include "card.h"

#include <stdbool.h>

#define DECK_LENGTH 50

typedef struct Deck {
  Card *cards;
  int count;
  int top;
} Deck;

void deck_reset(Deck *deck);
Card deck_draw(Deck *deck);
void deck_shuffle(Deck *deck);
bool deck_is_empty(Deck *deck);
