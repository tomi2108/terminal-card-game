#pragma once

#include "card.h"
#include "da.h"
#include "data.h"
#include "deck.h"
#include "element.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct Deck {
  Card *cards;
  int top;
} Deck;

Card deck_draw(Deck *deck);
void deck_shuffle(Deck *deck);
bool deck_is_empty(Deck *deck);
void deck_recycle(Deck *deck, Card *discard);

Deck deck_get_starter(Element element1, Element element2);
void deck_destroy(Deck *deck);

void deck_add(Deck *deck, Card card);
