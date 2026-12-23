#include "deck.h"
#include "da.h"
#include "element.h"

Card deck_draw(Deck *deck) {
  if (deck_is_empty(deck))
    return (Card){0};

  assert(deck->top == arr_len(deck->cards) - 1);
  Card card = deck->cards[deck->top];
  arr_remove(deck->cards, deck->top);
  deck->top--;
  assert(deck->top == arr_len(deck->cards) - 1);
  return card;
}

void deck_shuffle(Deck *deck) {
  for (int i = deck->top; i > 0; i--) {
    int j = rand() % (i + 1);
    Card temp = deck->cards[i];
    deck->cards[i] = deck->cards[j];
    deck->cards[j] = temp;
  }
}

bool deck_is_empty(Deck *deck) { return !deck || deck->top < 0; }

void deck_recycle(Deck *deck, Card *discard) {
  if (!deck || !discard)
    return;

  for (int i = arr_len(discard) - 1; i >= 0; i--) {
    arr_push(deck->cards, discard[i]);
    deck->top++;
  }

  while (arr_len(discard) > 0)
    arr_remove(discard, 0);

  deck_shuffle(deck);
}

void deck_destroy(Deck *deck) {
  if (!deck)
    return;
  arr_free(deck->cards);
}

Deck deck_get_starter(Element element1, Element element2) {
  Deck deck = {0};

  Card *cards = data_manager_get_cards();
  int count = data_manager_get_cards_count();

  for (int i = 0; i < count; i++) {
    if (!cards[i].starter)
      continue;
    if (cards[i].element != element1 && cards[i].element != element2)
      continue;
    arr_push(deck.cards, cards[i]);
  }

  deck.top = arr_len(deck.cards) - 1;
  return deck;
}

void deck_add(Deck *deck, Card card) {
  // TODO: maybe we should handle copies here
  arr_push(deck->cards, card);
  deck->top++;
}
