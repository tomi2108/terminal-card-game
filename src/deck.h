#pragma once

#include "card.h"
#include "data.h"
#include "deck.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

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
void deck_recycle(Deck *deck, Card *discard, int *discard_count);

Deck deck_get_starter(Element element);
void deck_destroy(Deck *deck);
