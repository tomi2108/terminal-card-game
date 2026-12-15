#include "deck.h"

void deck_reset(Deck *deck) {
  deck->top = deck->count;
  deck_shuffle(deck);
}

Card deck_draw(Deck *deck) {
  Card card = deck->cards[deck->top];
  deck->top--;
  return card;
}

void deck_shuffle(Deck *deck) {
  // TODO
}

bool deck_is_empty(Deck *deck) {
  // TODO
  return true;
}
